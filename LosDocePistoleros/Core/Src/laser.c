#include "laser.h"

static bool encendido = false;
static uint32_t t_inicio  = 0;

void laser_init(void)
{
    HAL_GPIO_WritePin(LASER_GPIO_Port, LASER_Pin, GPIO_PIN_RESET);
    encendido = false;
}

void laser_pulso(void)
{
    HAL_GPIO_WritePin(LASER_GPIO_Port, LASER_Pin, GPIO_PIN_SET);
    t_inicio  = HAL_GetTick();
    encendido = true;
}

void laser_update(void)
{
    if (encendido && (HAL_GetTick() - t_inicio) >= LASER_DURACION) {
        HAL_GPIO_WritePin(LASER_GPIO_Port, LASER_Pin, GPIO_PIN_RESET);
        encendido = false;
    }
}

bool laser_activo(void) { return encendido; }
