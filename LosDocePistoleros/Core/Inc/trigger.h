#ifndef TRIGGER_H
#define TRIGGER_H

#include "main.h"
#include <stdbool.h>

#define BALAS_MAX           10      // máximo de pulsaciones del botón
#define RETROCESO        1000    // mínimo entre disparos

void    trigger_exti(uint16_t GPIO_Pin);  // la llama HAL_GPIO_EXTI_Callback en cuanto se pulsa el botón
bool    trigger_consume(void);            // true si se puede disparar y entonces se gasta una bala
void    trigger_reset(void);              // reset de balas (10 balas de nuevo)
uint8_t trigger_balas(void);              // balas que quedan (LCD)
bool    trigger_sin_balas(void);          // true si no queda ninguna
bool    trigger_cambio(void);             // true una vez cada vez que cambian las balas
bool    trigger_penalizar_tiempo(void);   // resta 1 bala al agotar los 5 s sin disparar

#endif
