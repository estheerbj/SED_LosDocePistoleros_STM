#include "zumbador.h"

/* Notas musicales en octavas 6-7 (banda de máximo volumen del zumbador) */
#define NOTE_D6   1175U
#define NOTE_E6   1319U
#define NOTE_F6   1397U
#define NOTE_FS6  1480U
#define NOTE_G6   1568U
#define NOTE_GS6  1661U
#define NOTE_A6   1760U
#define NOTE_AS6  1865U
#define NOTE_B6   1976U
#define NOTE_C7   2093U
#define NOTE_CS7  2217U
#define NOTE_D7   2349U
#define NOTE_DS7  2489U
#define NOTE_E7   2637U
#define NOTE_F7   2794U
#define NOTE_G7   3136U
#define REST      0U

typedef struct {
    uint16_t freq_hz;
    uint16_t duracion_ms;
} Nota_t;

/* 1. Canción completa de la Cantina de Star Wars (A + Puente + A + Final) */
static const Nota_t MELODIA_CANTINA[] = {
    /* --- Parte A (Frase 1) --- */
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 115U}, {NOTE_D7, 210U}, {NOTE_A6, 115U}, {REST, 115U},
    {NOTE_GS6, 115U}, {NOTE_A6, 230U}, {REST, 20U},
    {NOTE_A6, 115U}, {NOTE_GS6, 115U}, {NOTE_A6, 115U}, {NOTE_G6, 115U},
    {REST, 115U}, {NOTE_FS6, 115U}, {NOTE_G6, 115U}, {NOTE_FS6, 115U},
    {NOTE_F6, 340U}, {REST, 20U}, {NOTE_D6, 440U}, {REST, 40U},

    /* --- Parte A (Frase 2) --- */
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 115U}, {NOTE_D7, 210U}, {NOTE_A6, 115U}, {REST, 115U},
    {NOTE_GS6, 115U}, {NOTE_A6, 230U}, {REST, 20U},
    {NOTE_G6, 210U}, {REST, 25U}, {NOTE_G6, 320U}, {NOTE_FS6, 115U}, {NOTE_G6, 230U},
    {NOTE_C7, 115U}, {NOTE_AS6, 220U}, {NOTE_A6, 220U}, {NOTE_G6, 220U}, {REST, 30U},

    /* --- Parte A (Frase 3) --- */
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 115U}, {NOTE_D7, 210U}, {NOTE_A6, 115U}, {REST, 115U},
    {NOTE_GS6, 115U}, {NOTE_A6, 230U}, {REST, 20U},
    {NOTE_C7, 210U}, {REST, 25U}, {NOTE_C7, 320U}, {NOTE_A6, 115U}, {NOTE_G6, 230U},
    {NOTE_F6, 420U}, {REST, 20U}, {NOTE_D6, 440U}, {REST, 40U},

    /* --- Turnaround --- */
    {NOTE_D6, 420U}, {NOTE_F6, 420U},
    {NOTE_A6, 420U}, {NOTE_C7, 420U},
    {NOTE_DS7, 220U}, {NOTE_D7, 220U}, {NOTE_GS6, 115U}, {NOTE_A6, 340U},
    {NOTE_F6, 460U}, {REST, 140U},

    /* --- Puente (Parte B) --- */
    {NOTE_F6, 210U}, {NOTE_A6, 210U}, {NOTE_F6, 210U}, {NOTE_A6, 210U},
    {NOTE_F6, 115U}, {NOTE_A6, 210U}, {NOTE_F6, 115U}, {REST, 115U},
    {NOTE_E6, 115U}, {NOTE_F6, 240U}, {REST, 30U},

    {NOTE_F6, 210U}, {NOTE_A6, 210U}, {NOTE_F6, 210U}, {NOTE_A6, 210U},
    {NOTE_F6, 115U}, {NOTE_A6, 210U}, {NOTE_E6, 115U}, {REST, 115U},
    {NOTE_D6, 450U}, {REST, 40U},

    {NOTE_F6, 210U}, {NOTE_A6, 210U}, {NOTE_F6, 210U}, {NOTE_A6, 210U},
    {NOTE_F6, 115U}, {NOTE_A6, 210U}, {NOTE_F6, 115U}, {REST, 115U},
    {NOTE_E6, 115U}, {NOTE_F6, 240U}, {REST, 30U},

    {NOTE_G6, 210U}, {REST, 25U}, {NOTE_G6, 210U}, {NOTE_FS6, 115U}, {NOTE_G6, 230U},
    {NOTE_AS6, 220U}, {NOTE_A6, 220U}, {NOTE_G6, 220U}, {NOTE_F6, 240U}, {REST, 40U},

    /* --- Retorno final y cierre --- */
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 210U}, {REST, 20U}, {NOTE_D7, 210U}, {REST, 20U},
    {NOTE_A6, 115U}, {NOTE_D7, 210U}, {NOTE_A6, 115U}, {REST, 115U},
    {NOTE_GS6, 115U}, {NOTE_A6, 230U}, {REST, 20U},
    {NOTE_D7, 220U}, {NOTE_C7, 115U}, {NOTE_AS6, 115U}, {NOTE_A6, 115U},
    {NOTE_G6, 115U}, {NOTE_F6, 115U}, {NOTE_E6, 115U}, {NOTE_D6, 520U},
    {REST, 500U}
};

/* 2. Efecto de disparo láser retro (barrido descendente rápido) */
static const Nota_t SONIDO_DISPARO_RETRO[] = {
    {2900U, 10U}, {2650U, 10U}, {2400U, 10U}, {2150U, 10U},
    {1900U, 11U}, {1650U, 11U}, {1400U, 12U}, {1180U, 14U},
    {980U,  16U}
};

/* 3. Canción de fin de partida: El Bueno, el Feo y el Malo (Los Doce Pistoleros) */
static const Nota_t MELODIA_FIN_PARTIDA[] = {
    /* Motivo 1 */
    {NOTE_A6, 130U}, {NOTE_D7, 130U}, {NOTE_A6, 130U}, {NOTE_D7, 130U},
    {NOTE_A6, 560U}, {REST, 40U},
    {NOTE_F6, 260U}, {NOTE_G6, 260U}, {NOTE_D6, 580U}, {REST, 140U},

    /* Motivo 2 */
    {NOTE_A6, 130U}, {NOTE_D7, 130U}, {NOTE_A6, 130U}, {NOTE_D7, 130U},
    {NOTE_A6, 560U}, {REST, 40U},
    {NOTE_F6, 260U}, {NOTE_G6, 260U}, {NOTE_C7, 580U}, {REST, 140U},

    /* Motivo 3 */
    {NOTE_A6, 130U}, {NOTE_D7, 130U}, {NOTE_A6, 130U}, {NOTE_D7, 130U},
    {NOTE_A6, 560U}, {REST, 40U},
    {NOTE_C7, 140U}, {NOTE_AS6, 140U}, {NOTE_G6, 260U}, {NOTE_F6, 260U},
    {NOTE_D6, 650U}, {REST, 120U},

    /* Cadencia final del duelo */
    {NOTE_D6, 180U}, {REST, 20U}, {NOTE_D6, 180U}, {NOTE_F6, 220U},
    {NOTE_G6, 220U}, {NOTE_A6, 360U}, {NOTE_C7, 220U}, {NOTE_D7, 750U}
};

static const Nota_t *secuencia_actual = NULL;
static uint16_t      total_notas      = 0U;
static uint16_t      indice_nota      = 0U;
static uint32_t      t_inicio_nota    = 0U;
static bool          en_bucle         = false;

static void zumbador_aplicar_frecuencia(uint16_t freq_hz)
{
    if (freq_hz == REST)
    {
        __HAL_TIM_SET_COMPARE(ZUMBADOR_TIM, ZUMBADOR_CH1, 0U);
        __HAL_TIM_SET_COMPARE(ZUMBADOR_TIM, ZUMBADOR_CH2, 0U);
        return;
    }

    /* Reloj del timer = 1 MHz (PSC = 95) -> ARR = (1.000.000 / freq) - 1 */
    uint32_t arr = (1000000UL / (uint32_t)freq_hz) - 1UL;
    uint32_t ccr = arr / 2UL;

    __HAL_TIM_SET_AUTORELOAD(ZUMBADOR_TIM, arr);
    __HAL_TIM_SET_COMPARE(ZUMBADOR_TIM, ZUMBADOR_CH1, ccr);
    __HAL_TIM_SET_COMPARE(ZUMBADOR_TIM, ZUMBADOR_CH2, ccr);
    __HAL_TIM_SET_COUNTER(ZUMBADOR_TIM, 0U);
}

static void zumbador_lanzar(const Nota_t *melodia, uint16_t num_notas, bool repetir)
{
    secuencia_actual = melodia;
    total_notas      = num_notas;
    indice_nota      = 0U;
    t_inicio_nota    = HAL_GetTick();
    en_bucle         = repetir;
    zumbador_aplicar_frecuencia(secuencia_actual[0].freq_hz);
}

void zumbador_init(void)
{
    HAL_TIM_PWM_Start(ZUMBADOR_TIM, ZUMBADOR_CH1);
    HAL_TIM_PWM_Start(ZUMBADOR_TIM, ZUMBADOR_CH2);
    zumbador_apagar();
}

void zumbador_apagar(void)
{
    secuencia_actual = NULL;
    total_notas      = 0U;
    indice_nota      = 0U;
    en_bucle         = false;
    __HAL_TIM_SET_COMPARE(ZUMBADOR_TIM, ZUMBADOR_CH1, 0U);
    __HAL_TIM_SET_COMPARE(ZUMBADOR_TIM, ZUMBADOR_CH2, 0U);
}

void zumbador_cantina(void)
{
    zumbador_lanzar(MELODIA_CANTINA,
                    (uint16_t)(sizeof(MELODIA_CANTINA) / sizeof(Nota_t)),
                    true);
}

bool zumbador_cantina_activa(void)
{
    return (secuencia_actual == MELODIA_CANTINA);
}

void zumbador_disparo(void)
{
    zumbador_lanzar(SONIDO_DISPARO_RETRO,
                    (uint16_t)(sizeof(SONIDO_DISPARO_RETRO) / sizeof(Nota_t)),
                    false);
}

void zumbador_fin_partida(void)
{
    zumbador_lanzar(MELODIA_FIN_PARTIDA,
                    (uint16_t)(sizeof(MELODIA_FIN_PARTIDA) / sizeof(Nota_t)),
                    false);
}

void zumbador_update(void)
{
    if (secuencia_actual == NULL) return;

    uint32_t ahora = HAL_GetTick();
    if ((ahora - t_inicio_nota) >= secuencia_actual[indice_nota].duracion_ms)
    {
        indice_nota++;
        if (indice_nota >= total_notas)
        {
            if (en_bucle)
            {
                indice_nota   = 0U;
                t_inicio_nota = ahora;
                zumbador_aplicar_frecuencia(secuencia_actual[0].freq_hz);
            }
            else
            {
                zumbador_apagar();
            }
        }
        else
        {
            t_inicio_nota = ahora;
            zumbador_aplicar_frecuencia(secuencia_actual[indice_nota].freq_hz);
        }
    }
}
