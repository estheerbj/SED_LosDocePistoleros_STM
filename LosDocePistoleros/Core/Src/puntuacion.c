#include "puntuacion.h"
#include "fotodiodo.h"
#include "laser.h"

static const uint16_t PUNTOS_BOTELLA[NUM_FOTODIODOS] = {
    PUNTOS_BOTELLA_1,
    PUNTOS_BOTELLA_2,
    PUNTOS_BOTELLA_3
};

static uint16_t puntos_actuales = 0;
static uint16_t puntos_record   = 0;
static bool     impacto_previo[NUM_FOTODIODOS] = {false};
static bool     disparo_anotado = false;
static bool     flag_cambio     = true;

void puntuacion_init(void)
{
    puntos_record = 0;
    puntuacion_reset();
}

void puntuacion_reset(void)
{
    puntos_actuales = 0;
    disparo_anotado = false;
    for (uint8_t i = 0; i < NUM_FOTODIODOS; i++) {
        impacto_previo[i] = false;
    }
    flag_cambio = true;
}

void puntuacion_sumar_botella(uint8_t indice)
{
    if (indice >= NUM_FOTODIODOS) return;

    puntos_actuales += PUNTOS_BOTELLA[indice];
    if (puntos_actuales > puntos_record) {
        puntos_record = puntos_actuales;
    }
    flag_cambio = true;
}

void puntuacion_update(void)
{
    /* Cuando termina el pulso del láser, habilitamos anotar el siguiente disparo */
    if (!laser_activo()) {
        disparo_anotado = false;
    }

    for (uint8_t i = 0; i < NUM_FOTODIODOS; i++) {
        bool impacto_actual = fotodiodo_impacto(i);
        bool flanco = impacto_actual && !impacto_previo[i];
        impacto_previo[i] = impacto_actual;

        /* 1 disparo = máximo 1 acierto, y solo mientras el láser está disparando */
        if (flanco && laser_activo() && !disparo_anotado) {
            disparo_anotado = true;
            puntuacion_sumar_botella(i);
        }
    }
}

uint16_t puntuacion_get_actual(void)
{
    return puntos_actuales;
}

uint16_t puntuacion_get_record(void)
{
    return puntos_record;
}

bool puntuacion_cambio(void)
{
    if (flag_cambio) {
        flag_cambio = false;
        return true;
    }
    return false;
}
