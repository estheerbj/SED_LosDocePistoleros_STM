#include "servo.h"

extern TIM_HandleTypeDef htim1;   /* lo genera CubeMX en main.c */

/* Cada servo tiene su propia maquina de estados de 2 estados */
typedef enum {
    SERVO_ARRIBA,    /* botella de pie                              */
    SERVO_CAIDO      /* botella tumbada, esperando para volver a subir */
} EstadoServo;

/* Tabla: indice de servo -> canal del timer (PE9, PE11, PE13) */
static const uint32_t canal[NUM_SERVOS] = {
    TIM_CHANNEL_1,   /* SERVO1 -> PE9  */
    TIM_CHANNEL_2,   /* SERVO2 -> PE11 */
    TIM_CHANNEL_3    /* SERVO3 -> PE13 */
};

static EstadoServo estado[NUM_SERVOS];
static uint32_t    t_caida[NUM_SERVOS];

void servo_set_us(uint8_t indice, uint16_t us)
{
    if (indice >= NUM_SERVOS) return;
    __HAL_TIM_SET_COMPARE(&htim1, canal[indice], us);
}

void servo_init(void)
{
    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
        servo_set_us(i, SERVO_US_ARRIBA);        /* primero el valor...        */
        HAL_TIM_PWM_Start(&htim1, canal[i]);     /* ...y despues arrancamos    */
        estado[i]  = SERVO_ARRIBA;
        t_caida[i] = 0;
    }
}

bool servo_tumbar(uint8_t indice)
{
    if (indice >= NUM_SERVOS)         return false;
    if (estado[indice] != SERVO_ARRIBA) return false;   /* ya esta caida */

    servo_set_us(indice, SERVO_US_ABAJO);
    estado[indice]  = SERVO_CAIDO;
    t_caida[indice] = HAL_GetTick();
    return true;
}

void servo_update(void)
{
    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
        if (estado[i] == SERVO_CAIDO &&
            (HAL_GetTick() - t_caida[i]) >= SERVO_T_CAIDO_MS)
        {
            servo_set_us(i, SERVO_US_ARRIBA);
            estado[i] = SERVO_ARRIBA;
        }
    }
}

bool servo_caido(uint8_t indice)
{
    if (indice >= NUM_SERVOS) return false;
    return (estado[indice] == SERVO_CAIDO);
}

void servo_reset(void)
{
    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
        servo_set_us(i, SERVO_US_ARRIBA);
        estado[i] = SERVO_ARRIBA;
    }
}

