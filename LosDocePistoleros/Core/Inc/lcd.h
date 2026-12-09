#ifndef LCD_H
#define LCD_H

#include "main.h"
#include <stdbool.h>

#define LCD_DIR_I2C   (0x27 << 1)   // dirección 0x27 (o 0x3F), desplazada para la HAL

void lcd_init(void);                    // empieza la inicialización (no bloquea)
void lcd_update(void);                  // llamar en cada vuelta del while(1)
void lcd_mostrar_balas(uint8_t balas);  // pide mostrar
bool lcd_listo(void);
void lcd_mostrar_puntos(uint16_t puntos);
void lcd_mostrar_tiempo(uint8_t segundos);
void lcd_mostrar_fin(void);// true cuando la inicialización ha terminado
void lcd_mostrar_fin_partida(void);

#endif
