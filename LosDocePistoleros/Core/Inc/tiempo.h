
#ifndef INC_TIEMPO_H_
#define INC_TIEMPO_H_

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define TIEMPO_BALA_SEG   5U

void    tiempo_init(void);        /* Muestra 05s en espera (timer parado)          */
void    tiempo_iniciar(void);     /* Arranca la cuenta atrás desde 05s             */
void    tiempo_reiniciar(void);   /* Reinicia a 05s (al disparar o pasar turno)    */
void    tiempo_detener(void);     /* Para TIM3 al acabarse las balas               */
void    tiempo_update(void);      /* Actualiza segundos y penaliza (en while(1))   */
uint8_t tiempo_segundos(void);    /* Devuelve los segundos restantes actuales      */

#endif /* INC_TIEMPO_H_ */
