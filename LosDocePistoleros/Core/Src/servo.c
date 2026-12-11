#include "servo.h"

extern TIM_HandleTypeDef htim1;   /* Configurado en tim.c (PSC=95, ARR=19999 -> 50 Hz) */

typedef enum {
    ESPERA_DETECCION = 0,  /* Botella de pie, servo parado esperando impacto del láser */
    MOVIMIENTO_IDA,        /* Girando en sentido horario para tumbar la botella        */
    ESPERA,                /* Servo parado manteniendo la botella tumbada              */
    MOVIMIENTO_VUELTA      /* Girando en sentido antihorario para levantar la botella  */
} EstadoServo;

typedef struct {
    bool           activo;         /* true = habilitado | false = desactivado (siempre quieto) */
    const uint32_t channel;        /* Canal hardware de TIM1 (PE9, PE11, PE13)                 */
    uint16_t       us_parado;      /* Punto muerto individual (~1500 us: súbelo/bájalo si gira solo) */
    uint16_t       us_horario;     /* Pulso giro ida (~1400 us: más bajo = más rápido)         */
    uint16_t       us_antihorario; /* Pulso giro vuelta (~1600 us: más alto = más rápido)      */
    uint32_t       t_ida_ms;       /* Tiempo girando a la ida (ms)                             */
    uint32_t       t_espera_ms;    /* Tiempo parado tumbado (ms)                               */
    uint32_t       t_vuelta_ms;    /* Tiempo girando a la vuelta (ms)                          */
    EstadoServo    estado;         /* Estado actual de la máquina                              */
    uint32_t       t_inicio;       /* Instante (ms) en el que entró en el estado actual        */
} Servo_t;

/* ============================================================================
 * TABLA DE CALIBRACIÓN INDIVIDUAL (AJUSTA AQUÍ CADA SERVO UNO POR UNO)
 *  - Pon 'true' solo en el servo que estés probando y 'false' en los demás.
 *  - Cuando los 3 estén calibrados, pon los tres a 'true'.
 * ============================================================================ */
static Servo_t servos[NUM_SERVOS] = {
    /* SERVO 0 -> Pin PE9 (TIM1_CH1) */
    [0] = {
        .activo         = true,
        .channel        = TIM_CHANNEL_1,
        .us_parado      = 1500U,
        .us_horario     = 1450U,
        .us_antihorario = 1550U,
        .t_ida_ms       = 650U,
        .t_espera_ms    = 1500U,
        .t_vuelta_ms    = 650U,
        .estado         = ESPERA_DETECCION,
        .t_inicio       = 0U
    },
    /* SERVO 1 -> Pin PE11 (TIM1_CH2) */
    [1] = {
        .activo         = true,
        .channel        = TIM_CHANNEL_2,
        .us_parado      = 1500U,
        .us_horario     = 1450U,
        .us_antihorario = 1550U,
        .t_ida_ms       = 650U,
        .t_espera_ms    = 1500U,
        .t_vuelta_ms    = 650U,
        .estado         = ESPERA_DETECCION,
        .t_inicio       = 0U
    },
    /* SERVO 2 -> Pin PE13 (TIM1_CH3) */
    [2] = {
        .activo         = true,
        .channel        = TIM_CHANNEL_3,
        .us_parado      = 1500U,
        .us_horario     = 1450U,
        .us_antihorario = 1550U,
        .t_ida_ms       = 650U,
        .t_espera_ms    = 1500U,
        .t_vuelta_ms    = 650U,
        .estado         = ESPERA_DETECCION,
        .t_inicio       = 0U
    }
};

static uint32_t t_ultima_tarea = 0U;

void servo_set_us(uint8_t indice, uint16_t us)
{
    if (indice >= NUM_SERVOS) return;
    __HAL_TIM_SET_COMPARE(&htim1, servos[indice].channel, us);
}

void servo_init(void)
{
    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
        servo_set_us(i, servos[i].us_parado);      /* Fija pulso neutro antes de arrancar */
        HAL_TIM_PWM_Start(&htim1, servos[i].channel);
        servos[i].estado   = ESPERA_DETECCION;
        servos[i].t_inicio = 0U;
    }
    t_ultima_tarea = HAL_GetTick();
}

void servo_habilitar(uint8_t indice, bool activo)
{
    if (indice >= NUM_SERVOS) return;

    servos[indice].activo = activo;
    if (!activo)
    {
        servo_set_us(indice, servos[indice].us_parado);
        servos[indice].estado   = ESPERA_DETECCION;
        servos[indice].t_inicio = 0U;
    }
}

bool servo_tumbar(uint8_t indice)
{
    if (indice >= NUM_SERVOS) return false;
    if (!servos[indice].activo) return false;
    if (servos[indice].estado != ESPERA_DETECCION) return false;

    servo_set_us(indice, servos[indice].us_horario);
    servos[indice].t_inicio = HAL_GetTick();
    servos[indice].estado   = MOVIMIENTO_IDA;
    return true;
}

void servo_update(void)
{
    uint32_t ahora = HAL_GetTick();

    /* Planificador cooperativo: se ejecuta cada 20 ms (periodo de 50 Hz del servo) */
    if ((ahora - t_ultima_tarea) < SERVO_PERIODO_TAREA_MS) return;
    t_ultima_tarea = ahora;

    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
        if (!servos[i].activo)
        {
            servo_set_us(i, servos[i].us_parado);
            servos[i].estado = ESPERA_DETECCION;
            continue;
        }

        switch (servos[i].estado)
        {
            case ESPERA_DETECCION:
                /* Permanece quieto en su punto muerto */
                break;

            case MOVIMIENTO_IDA:
                if ((ahora - servos[i].t_inicio) >= servos[i].t_ida_ms)
                {
                    servo_set_us(i, servos[i].us_parado);
                    servos[i].t_inicio = ahora;
                    servos[i].estado   = ESPERA;
                }
                break;

            case ESPERA:
                if ((ahora - servos[i].t_inicio) >= servos[i].t_espera_ms)
                {
                    servo_set_us(i, servos[i].us_antihorario);
                    servos[i].t_inicio = ahora;
                    servos[i].estado   = MOVIMIENTO_VUELTA;
                }
                break;

            case MOVIMIENTO_VUELTA:
                if ((ahora - servos[i].t_inicio) >= servos[i].t_vuelta_ms)
                {
                    servo_set_us(i, servos[i].us_parado);
                    servos[i].estado = ESPERA_DETECCION;
                }
                break;
        }
    }
}

bool servo_caido(uint8_t indice)
{
    if (indice >= NUM_SERVOS) return false;
    return (servos[indice].estado != ESPERA_DETECCION);
}

void servo_reset(void)
{
    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
        servo_set_us(i, servos[i].us_parado);
        servos[i].estado   = ESPERA_DETECCION;
        servos[i].t_inicio = 0U;
    }
}
