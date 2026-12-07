#include "servo.h"

extern TIM_HandleTypeDef htim1;   /* lo genera CubeMX en main.c */

/* Cada servo tiene su propia maquina de estados de 2 estados */
typedef enum {
    ESPERA_DETECCION,    /* botella de pie, servo parado, esperando impacto del láser                             */
    IDA,      /* girando en sentido horario (1400) durante T_IDA_MS     */
	ESPERA,	  /* servo parado (1500) durante T_ESPERA_MS                */
	VUELTA    /* girando en sentido antihorario (1600) durante T_VUELTA */
} EstadoServo;

/* Tabla: indice de servo -> canal del timer (PE9, PE11, PE13) */
static const uint32_t canal[NUM_SERVOS] = {
    TIM_CHANNEL_1,   /* SERVO1 -> PE9  */
    TIM_CHANNEL_2,   /* SERVO2 -> PE11 */
    TIM_CHANNEL_3    /* SERVO3 -> PE13 */
};

static EstadoServo estado[NUM_SERVOS];
static uint32_t    t_inicio[NUM_SERVOS];

void servo_set_us(uint8_t indice, uint16_t us)
{
    if (indice >= NUM_SERVOS) return;
    __HAL_TIM_SET_COMPARE(&htim1, canal[indice], us);
}

void servo_init(void)
{
    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
    	servo_set_us(i, SERVO_US_PARADO);      /* primero fijamos 1500 us (parado) */
    	HAL_TIM_PWM_Start(&htim1, canal[i]);   /* después arrancamos el PWM        */
        estado[i]   = ESPERA_DETECCION;
    	t_inicio[i] = 0;
    }
}

bool servo_tumbar(uint8_t indice)
{
    if (indice >= NUM_SERVOS)         return false;
    /* Condición de seguridad: si ya se está moviendo, ignoramos nuevas detecciones */
    if (estado[indice] != ESPERA_DETECCION) return false;

    servo_set_us(indice, SERVO_US_HORARIO);
    t_inicio[indice] = HAL_GetTick();
    estado[indice]  = IDA;
    return true;
}

void servo_update(void)
{
	uint32_t ahora = HAL_GetTick();

	for (uint8_t i = 0; i < NUM_SERVOS; i++)
	{
	    switch (estado[i])
	    {
	         case ESPERA_DETECCION:
	                /* Permanece parado esperando bandera de detección */
	         break;

	         case IDA:
	        	 if ((ahora - t_inicio[i]) >= SERVO_T_IDA_MS)
	             {
	                  servo_set_us(i, SERVO_US_PARADO);
	                  t_inicio[i] = ahora;
	                  estado[i]   = ESPERA;
	              }
	          break;

	          case ESPERA:
	              if ((ahora - t_inicio[i]) >= SERVO_T_ESPERA_MS)
	              {
	                  servo_set_us(i, SERVO_US_ANTIHORARIO);
	                  t_inicio[i] = ahora;
	                  estado[i]   = VUELTA;
	               }
	          break;

	          case VUELTA:
	              if ((ahora - t_inicio[i]) >= SERVO_T_VUELTA_MS)
	              {
	                  servo_set_us(i, SERVO_US_PARADO);
	                  estado[i] = ESPERA_DETECCION;
	              }
	          break;
	     }
	}
}

bool servo_caido(uint8_t indice)
{
    if (indice >= NUM_SERVOS) return false;
    return (estado[indice] != ESPERA_DETECCION);
}

void servo_reset(void)
{
    for (uint8_t i = 0; i < NUM_SERVOS; i++)
    {
    	servo_set_us(i, SERVO_US_PARADO);
    	estado[i]   = ESPERA_DETECCION;
    	t_inicio[i] = 0;
    }
}

