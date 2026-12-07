

#ifndef INC_SERVO_H_
#define INC_SERVO_H_


#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define NUM_SERVOS  3

/* Anchos de pulso en microsegundos para servo de 360 grados (PSC=95, ARR=19999 -> 1 cuenta = 1 us) */
#define SERVO_US_PARADO         1500   /* servo completamente quieto (neutro)   */
#define SERVO_US_HORARIO        1400   /* giro sentido horario (ida)            */
#define SERVO_US_ANTIHORARIO    1600   /* giro sentido antihorario (vuelta)     */

/* Tiempos calibrados en milisegundos (ajústalos probando en la maqueta física) */
#define SERVO_T_IDA_MS          650   /* tiempo girando en sentido horario     */
#define SERVO_T_ESPERA_MS       1500   /* tiempo parado antes de volver         */
#define SERVO_T_VUELTA_MS       650    /* tiempo girando en sentido antihorario */

void servo_init(void);                       /* arranca los 3 PWM y deja las botellas arriba (en estado parado) */
void servo_update(void);                     /* máquina de estados: llamar en cada vuelta del while(1)           */
bool servo_tumbar(uint8_t indice);           /* 0, 1 o 2. Lanza secuencia si está libre            */
bool servo_caido(uint8_t indice);            /* true mientras la botella esta tumbada        */
void servo_reset(void);                      /* todas arriba (para reiniciar la partida)     */
void servo_set_us(uint8_t indice, uint16_t us); /* solo para pruebas / calibracion           */

#endif /* INC_SERVO_H_ */
