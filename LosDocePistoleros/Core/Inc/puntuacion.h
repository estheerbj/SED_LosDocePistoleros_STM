#ifndef INC_PUNTUACION_H_
#define INC_PUNTUACION_H_

#include <stdint.h>
#include <stdbool.h>

#define PUNTOS_POR_ACIERTO  100U

void     puntuacion_init(void);
void     puntuacion_reset(void);
void     puntuacion_update(void);

uint16_t puntuacion_get_actual(void);
uint16_t puntuacion_get_record(void);
bool     puntuacion_cambio(void);

#endif /* INC_PUNTUACION_H_ */
