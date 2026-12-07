

#ifndef INC_SERVO_H_
#define INC_SERVO_H_


#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define NUM_SERVOS          3U

/* Anchos de pulso en microsegundos (con PSC=95 a 96 MHz, 1 cuenta = 1 us).
 * EMPIEZA CON ESTOS VALORES SEGUROS (1000-2000 us) y ve ampliando hacia
 * 500 / 2500 us solo si el servo lo admite sin zumbar en los extremos. */
#define SERVO_US_ARRIBA     1000U   /* botella de pie   */
#define SERVO_US_ABAJO      2000U   /* botella tumbada  */
#define SERVO_T_CAIDO_MS    600U    /* tiempo tumbada antes de volver a subir */

void servo_init(void);                       /* arranca los 3 PWM y deja las botellas arriba */
void servo_update(void);                     /* llamar en cada vuelta del while(1)           */
bool servo_tumbar(uint8_t indice);           /* 0, 1 o 2. true si acepta la orden            */
bool servo_caido(uint8_t indice);            /* true mientras la botella esta tumbada        */
void servo_reset(void);                      /* todas arriba (para reiniciar la partida)     */
void servo_set_us(uint8_t indice, uint16_t us); /* solo para pruebas / calibracion           */

#endif /* INC_SERVO_H_ */
