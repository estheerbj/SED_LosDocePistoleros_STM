#ifndef INC_SERVO_H_
#define INC_SERVO_H_

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define NUM_SERVOS              3U
#define SERVO_PERIODO_TAREA_MS  20U   /* Sincronizado con los 50 Hz (20 ms) del PWM */

void servo_init(void);                          /* Arranca los 3 PWM en su punto muerto      */
void servo_update(void);                        /* Tarea periódica cooperativa cada 20 ms    */
bool servo_tumbar(uint8_t indice);              /* 0, 1 o 2. Lanza secuencia si está libre   */
bool servo_caido(uint8_t indice);               /* true mientras está en mitad de secuencia  */
void servo_reset(void);                         /* Detiene todos los servos y reinicia FSM   */
void servo_habilitar(uint8_t indice, bool activo); /* Activa o desactiva un servo concreto   */
void servo_set_us(uint8_t indice, uint16_t us); /* Ajuste manual directo de ancho de pulso   */

#endif /* INC_SERVO_H_ */
