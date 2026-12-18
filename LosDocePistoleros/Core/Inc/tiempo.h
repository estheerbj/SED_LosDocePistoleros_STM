#ifndef INC_TIEMPO_H_
#define INC_TIEMPO_H_

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define TIEMPO_PARTIDA_SEG   60

void    tiempo_init(void);        /* Muestra 60s en espera (timer parado)           */
void    tiempo_iniciar(void);     /* Arranca la cuenta atrás de 60s                 */
void    tiempo_reiniciar(void);   /* Reinicia a 60s al empezar partida              */
void    tiempo_detener(void);     /* Para TIM3 al terminar la partida               */
void    tiempo_update(void);      /* Descuenta 1 s cada vez que salta TIM3          */
uint8_t tiempo_segundos(void);    /* Devuelve los segundos restantes actuales       */
bool    tiempo_agotado(void);     /* true cuando la cuenta atrás llega a 0          */

#endif /* INC_TIEMPO_H_ */
