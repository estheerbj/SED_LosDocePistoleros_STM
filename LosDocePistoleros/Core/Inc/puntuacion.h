#ifndef INC_PUNTUACION_H_
#define INC_PUNTUACION_H_

#include <stdint.h>
#include <stdbool.h>

#define PUNTOS_BOTELLA_1    25   /* Botella 1 (sensor 0 / PA1): menos puntos */
#define PUNTOS_BOTELLA_2    50   /* Botella 2 (sensor 1 / PA2): puntos medios */
#define PUNTOS_BOTELLA_3   100   /* Botella 3 (sensor 2 / PA3): más puntos */

void     puntuacion_init(void);
void     puntuacion_reset(void);
void     puntuacion_update(void);
void     puntuacion_sumar_botella(uint8_t indice);

uint16_t puntuacion_get_actual(void);
uint16_t puntuacion_get_record(void);
bool     puntuacion_cambio(void);

#endif /* INC_PUNTUACION_H_ */
