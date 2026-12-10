#include "lcd.h"
#include "trigger.h"     // para BALAS_MAX

extern I2C_HandleTypeDef hi2c3;

// Bits del módulo PCF8574 (conexión habitual): P0=RS, P1=RW, P2=E, P3=luz, P4..P7=D4..D7
#define LCD_RS   0x01
#define LCD_E    0x04
#define LCD_LUZ  0x08

static bool     listo = false;      // true al terminar la inicialización
static uint8_t  paso = 0;           // paso actual de la inicialización
static uint32_t t_ref = 0;          // instante del último paso
static uint32_t espera_ms = 50;     // espera antes del siguiente paso

static bool     pendiente = false;  // hay un valor nuevo de balas por escribir
static uint8_t  balas_pend = 0;

static bool     pendiente_pts = false;
static uint16_t puntos_pend = 0;

static bool     pendiente_tiempo = false;
static uint8_t  tiempo_pend = 5;

static bool     pendiente_reinicio = false;

static bool     pendiente_fin = false; // petición para escribir FIN DE PARTIDA arriba

// Envía un nibble (4 bits) con un pulso en E
static void lcd_nibble(uint8_t nibble, uint8_t rs)
{
    uint8_t dato = (uint8_t)((nibble << 4) | LCD_LUZ | rs);
    uint8_t buf[2] = { (uint8_t)(dato | LCD_E), dato };   // E=1 y luego E=0
    HAL_I2C_Master_Transmit(&hi2c3, LCD_DIR_I2C, buf, 2, 10);
}

static void lcd_comando(uint8_t c) { lcd_nibble(c >> 4, 0); lcd_nibble(c & 0x0F, 0); }
static void lcd_dato(uint8_t c)    { lcd_nibble(c >> 4, LCD_RS); lcd_nibble(c & 0x0F, LCD_RS); }

void lcd_init(void)
{
    listo = false;
    paso = 0;
    t_ref = HAL_GetTick();
    espera_ms = 50;                    // la LCD necesita >40 ms tras alimentarse
}

bool lcd_listo(void) { return listo; }

void lcd_mostrar_balas(uint8_t balas)
{
    balas_pend = balas;
    pendiente = true;                  // se escribe en lcd_update cuando esté lista
}

void lcd_mostrar_puntos(uint16_t puntos)
{
    puntos_pend = puntos;
    pendiente_pts = true;
}

void lcd_mostrar_tiempo(uint8_t segundos)
{
    tiempo_pend = segundos;
    pendiente_tiempo = true;
}

void lcd_mostrar_fin(void)
{
    pendiente = false;                 // evita que un refresco de balas lo pise
    pendiente_tiempo = false;
    pendiente_fin = true;
}

void lcd_mostrar_reinicio(void)
{
    pendiente = false;
    pendiente_tiempo = false;
    pendiente_fin = false;
    pendiente_reinicio = true;
}

void lcd_update(void)
{
    // Inicialización por pasos, sin bloquear
    if (!listo) {
        if ((HAL_GetTick() - t_ref) < espera_ms) return;   // aún toca esperar

        switch (paso) { // Secuencia de arranque LCD
            case 0: lcd_nibble(0x3, 0); espera_ms = 6; break;   // modo 8 bits (1ª vez)
            case 1: lcd_nibble(0x3, 0); espera_ms = 2; break;   // (2ª vez)
            case 2: lcd_nibble(0x3, 0); espera_ms = 2; break;   // (3ª vez)
            case 3: lcd_nibble(0x2, 0); espera_ms = 2; break;   // pasa a modo 4 bits
            case 4: lcd_comando(0x28);  espera_ms = 2; break;   // 4 bits, 2 líneas
            case 5: lcd_comando(0x0C);  espera_ms = 2; break;   // pantalla on, sin cursor
            case 6: lcd_comando(0x01);  espera_ms = 4; break;   // borrar pantalla
            case 7: lcd_comando(0x06);  espera_ms = 2; listo = true; break; // avance del cursor
        }
        paso++;
        t_ref = HAL_GetTick();
        return;
    }

    // Escritura de balas en la línea 1 (16 caracteres para borrar "FIN DE PARTIDA" al reiniciar)
    if (pendiente) {
        pendiente = false;

        char txt[17] = "BALAS: 00 T: 05s";
        txt[7] = (char)('0' + balas_pend / 10);
        txt[8] = (char)('0' + balas_pend % 10);
        txt[13] = (char)('0' + (tiempo_pend / 10) % 10);
        txt[14] = (char)('0' + (tiempo_pend % 10));

        lcd_comando(0x80);                  // cursor al principio de la línea 1
        for (uint8_t i = 0; i < 16; i++) lcd_dato((uint8_t)txt[i]);
    }
    // Actualización rápida solo de los segundos en columnas 10..15 (0x8A)
    if (pendiente_tiempo) {
        pendiente_tiempo = false;

        char txt[7] = "T: 00s";
        txt[3] = (char)('0' + (tiempo_pend / 10) % 10);
        txt[4] = (char)('0' + (tiempo_pend % 10));

        lcd_comando(0x8A);
        for (uint8_t i = 0; i < 6; i++) lcd_dato((uint8_t)txt[i]);
        }
    // Escritura de FIN DE PARTIDA en la línea 1 (deja intacta la línea 2 con los puntos)
    if (pendiente_fin) {
        pendiente_fin = false;

        const char txt[17] = "FIN DE PARTIDA  ";
        lcd_comando(0x80);                  // cursor al principio de la línea 1
        for (uint8_t i = 0; i < 16; i++) lcd_dato((uint8_t)txt[i]);
    }

    if (pendiente_reinicio) {
        pendiente_reinicio = false;

        const char txt[17] = "REINICIO PARTIDA";
        lcd_comando(0x80);
        for (uint8_t i = 0; i < 16; i++) lcd_dato((uint8_t)txt[i]);
    }


    // Escritura de puntos en la línea 2
    if (pendiente_pts) {
        pendiente_pts = false;

        char txt[12] = "PUNTOS: 000";
        txt[8]  = (char)('0' + (puntos_pend / 100) % 10);
        txt[9]  = (char)('0' + (puntos_pend / 10) % 10);
        txt[10] = (char)('0' + (puntos_pend % 10));

        lcd_comando(0xC0);                  // cursor al principio de la línea 2
        for (uint8_t i = 0; i < 11; i++) lcd_dato((uint8_t)txt[i]);
    }
}
