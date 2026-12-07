#include "tiempo.h"
#include "lcd.h"
#include "trigger.h"

extern TIM_HandleTypeDef htim3;

static volatile bool flag_1s  = false;
static uint8_t       segundos = TIEMPO_BALA_SEG;
static bool          activo   = false;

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
    segundos = TIEMPO_BALA_SEG;
    activo   = false;
    lcd_mostrar_tiempo(segundos);
}

void tiempo_reiniciar(void)
{
    HAL_TIM_Base_Stop_IT(&htim3);
    __HAL_TIM_SET_COUNTER(&htim3, 0);
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);  /* Evita interrupción fantasma */
    flag_1s  = false;
    segundos = TIEMPO_BALA_SEG;
    activo   = true;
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
    segundos = 0;
    activo   = false;
    lcd_mostrar_tiempo(segundos);
}

void tiempo_update(void)
{
    if (!activo || !flag_1s) return;
    flag_1s = false;

    if (segundos > 1) {
        segundos--;
        lcd_mostrar_tiempo(segundos);
    } else {
        /* Han pasado los 5 segundos sin disparar: resta 1 bala */
        trigger_penalizar_tiempo();

        if (trigger_sin_balas()) {
            tiempo_detener();
        } else {
            segundos = TIEMPO_BALA_SEG;
            lcd_mostrar_tiempo(segundos);
        }
    }
}

uint8_t tiempo_segundos(void)
{
    return segundos;
}
