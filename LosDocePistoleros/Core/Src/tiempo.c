#include "tiempo.h"
#include "lcd.h"

extern TIM_HandleTypeDef htim3;

static volatile bool flag_1s  = false;
static uint8_t       segundos = TIEMPO_PARTIDA_SEG;
static bool          activo   = false;
static bool          agotado  = false;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3) {
        flag_1s = true;
    }
}

void tiempo_init(void)
{
    HAL_TIM_Base_Stop_IT(&htim3);
    flag_1s  = false;
    segundos = TIEMPO_PARTIDA_SEG;
    activo   = false;
    agotado  = false;
    lcd_mostrar_tiempo(segundos);
}

void tiempo_reiniciar(void)
{
    HAL_TIM_Base_Stop_IT(&htim3);
    __HAL_TIM_SET_COUNTER(&htim3, 0);
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);  /* Evita interrupción fantasma */
    flag_1s  = false;
    segundos = TIEMPO_PARTIDA_SEG;
    activo   = true;
    agotado  = false;
    lcd_mostrar_tiempo(segundos);
    HAL_TIM_Base_Start_IT(&htim3);
}

void tiempo_iniciar(void)
{
    tiempo_reiniciar();
}

void tiempo_detener(void)
{
    HAL_TIM_Base_Stop_IT(&htim3);
    flag_1s  = false;
    segundos = 0U;
    activo   = false;
    lcd_mostrar_tiempo(segundos);
}

void tiempo_update(void)
{
    if (!activo || !flag_1s) return;
    flag_1s = false;

    if (segundos > 1U) {
        segundos--;
        lcd_mostrar_tiempo(segundos);
    } else {
        /* Se ha acabado el minuto completo */
        HAL_TIM_Base_Stop_IT(&htim3);
        segundos = 0U;
        activo   = false;
        agotado  = true;
        lcd_mostrar_tiempo(0U);
    }
}

uint8_t tiempo_segundos(void)
{
    return segundos;
}

bool tiempo_agotado(void)
{
    return agotado;
}
