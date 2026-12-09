#ifndef INC_FOTODIODO_H_
#define INC_FOTODIODO_H_

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define NUM_FOTODIODOS    3U
#define UMBRAL_FOTODIODO  3700U

void     fotodiodo_init(void);
void     fotodiodo_update(void);
bool     fotodiodo_impacto(uint8_t indice);     /* 0, 1 o 2 */
bool     fotodiodo_algun_impacto(void);
uint32_t fotodiodo_get_valor(uint8_t indice);   /* 0, 1 o 2 */

#endif /* INC_FOTODIODO_H_ */
