#include "trigger.h"

#define DEBOUNCER  50

static volatile uint8_t flag_gatillo = 0;
static uint8_t balas = BALAS_MAX;
static bool cambio = true;
static bool hay_previo = false;
static uint32_t t_ultimo_disparo = 0;

void trigger_exti(uint16_t GPIO_Pin)
{
    static uint32_t t_ultimo = 0;
    uint32_t ahora = HAL_GetTick();

    if (GPIO_Pin == TRIGGER_Pin && (ahora - t_ultimo) > DEBOUNCER) {
        t_ultimo = ahora;
        flag_gatillo = 1;
    }
}

bool trigger_consume(void)
{
    if (!flag_gatillo) return false;
    flag_gatillo = 0;

    if (balas == 0) return false;         // sin balas
    if (hay_previo && (HAL_GetTick() - t_ultimo_disparo) < RETROCESO)
        return false;                     // en retroceso

    balas--;
    cambio = true;
    hay_previo = true;
    t_ultimo_disparo = HAL_GetTick();
    return true;                          // disparo válido
}

void trigger_reset(void)
{
    balas = BALAS_MAX;
    cambio = true;
    hay_previo = false;
    flag_gatillo = 0;
}

uint8_t trigger_balas(void)     { return balas; }
bool    trigger_sin_balas(void) { return balas == 0; }

bool trigger_cambio(void)
{
    if (cambio) { cambio = false; return true; }
    return false;
}

bool trigger_penalizar_tiempo(void)
{
    if (balas == 0) return false;
    balas--;
    cambio = true;
    return true;
}
