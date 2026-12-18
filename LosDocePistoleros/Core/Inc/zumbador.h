#ifndef INC_ZUMBADOR_H_
#define INC_ZUMBADOR_H_

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

extern TIM_HandleTypeDef htim9;

#define ZUMBADOR_TIM      (&htim9)
#define ZUMBADOR_CH1      TIM_CHANNEL_1   /* PE5 - Zumbador 1 */
#define ZUMBADOR_CH2      TIM_CHANNEL_2   /* PE6 - Zumbador 2 */

void zumbador_init(void);
void zumbador_update(void);

void zumbador_cantina(void);
bool zumbador_cantina_activa(void);
void zumbador_disparo(void);
void zumbador_fin_partida(void);
void zumbador_apagar(void);

#endif /* INC_ZUMBADOR_H_ */
