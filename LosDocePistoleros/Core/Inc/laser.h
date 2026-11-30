#ifndef LASER_H
#define LASER_H

#include "main.h"
#include <stdbool.h>

#define LASER_DURACION  100

void laser_init(void); // Inicio del laser a 0
void laser_pulso(void); //Enciende el laser 100 ms
void laser_update(void); // Apaga el laser
bool laser_activo(void); // Informa si el laser esta activo o no

#endif
