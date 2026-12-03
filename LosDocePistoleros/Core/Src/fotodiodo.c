#include "fotodiodo.h"

extern ADC_HandleTypeDef hadc1;

// Variables de live expressions
volatile uint16_t adc_buffer[NUM_FOTODIODOS] = {4095U, 4095U, 4095U};
volatile bool     impactos[NUM_FOTODIODOS]   = {false, false, false};

void fotodiodo_init(void)
{
    for (uint8_t i = 0; i < NUM_FOTODIODOS; i++)
    {
        adc_buffer[i] = 4095U;
        impactos[i]   = false;
    }

    HAL_GPIO_WritePin(GPIOD, LD1_Pin | LD2_Pin | LD4_Pin, GPIO_PIN_RESET);

    /* Arranca ADC1 + DMA2 Stream 0 en modo circular una única vez */
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buffer, NUM_FOTODIODOS);
}

void fotodiodo_update(void)
{
    for (uint8_t i = 0; i < NUM_FOTODIODOS; i++)
    {
        impactos[i] = (adc_buffer[i] < UMBRAL_FOTODIODO);
    }

    /* LEDs indicadores (LD3/PD14 queda libre para el fin de partida en main.c) */
    HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, impactos[0] ? GPIO_PIN_SET : GPIO_PIN_RESET); /* PD12: Fotodiodo 1 (PA1) */
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, impactos[1] ? GPIO_PIN_SET : GPIO_PIN_RESET); /* PD13: Fotodiodo 2 (PA2) */
    HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, impactos[2] ? GPIO_PIN_SET : GPIO_PIN_RESET); /* PD15: Fotodiodo 3 (PA3) */
}

bool fotodiodo_impacto(uint8_t indice)
{
    if (indice >= NUM_FOTODIODOS) return false;
    return impactos[indice];
}

bool fotodiodo_algun_impacto(void)
{
    return (impactos[0] || impactos[1] || impactos[2]);
}

uint32_t fotodiodo_get_valor(uint8_t indice)
{
    if (indice >= NUM_FOTODIODOS) return 4095U;
    return adc_buffer[indice];
}
