#include "fotodiodo.h"

extern ADC_HandleTypeDef hadc1;

#define DURACION_LED_IMPACTO_MS  150U

// Variables para Live Expressions: añade "adc_buffer" e "impactos"
volatile uint16_t adc_buffer[NUM_FOTODIODOS] = {4095U, 4095U, 4095U};
volatile bool     impactos[NUM_FOTODIODOS]   = {false, false, false};
static volatile uint32_t t_ultimo_impacto[NUM_FOTODIODOS] = {0U, 0U, 0U};

void fotodiodo_init(void)
{
    for (uint8_t i = 0; i < NUM_FOTODIODOS; i++)
    {
        adc_buffer[i]       = 4095U;
        impactos[i]         = false;
        t_ultimo_impacto[i] = 0U;
    }

    HAL_GPIO_WritePin(GPIOD, LD1_Pin | LD2_Pin | LD4_Pin, GPIO_PIN_RESET);

    /* Arranca ADC1 + DMA2 Stream 0 en modo circular una única vez */
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buffer, NUM_FOTODIODOS);
}

/* Se ejecuta automáticamente cada pocos microsegundos al terminar los 3 canales */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance == ADC1)
    {
        uint32_t ahora = HAL_GetTick();
        for (uint8_t i = 0; i < NUM_FOTODIODOS; i++)
        {
            if (adc_buffer[i] < UMBRAL_FOTODIODO)
            {
                impactos[i] = true;              /* Engancha el impacto aunque dure microsegundos */
                t_ultimo_impacto[i] = ahora;
            }
        }
    }
}

void fotodiodo_update(void)
{
    uint32_t ahora = HAL_GetTick();

    /* Mantiene el LED correspondiente encendido 150 ms tras detectar un impacto */
    bool led0 = impactos[0] || ((t_ultimo_impacto[0] != 0U) && ((ahora - t_ultimo_impacto[0]) < DURACION_LED_IMPACTO_MS));
    bool led1 = impactos[1] || ((t_ultimo_impacto[1] != 0U) && ((ahora - t_ultimo_impacto[1]) < DURACION_LED_IMPACTO_MS));
    bool led2 = impactos[2] || ((t_ultimo_impacto[2] != 0U) && ((ahora - t_ultimo_impacto[2]) < DURACION_LED_IMPACTO_MS));

    HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, led0 ? GPIO_PIN_SET : GPIO_PIN_RESET); /* PD12: Fotodiodo 1 (PA1) */
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, led1 ? GPIO_PIN_SET : GPIO_PIN_RESET); /* PD13: Fotodiodo 2 (PA2) */
    HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, led2 ? GPIO_PIN_SET : GPIO_PIN_RESET); /* PD15: Fotodiodo 3 (PA3) */
}

bool fotodiodo_impacto(uint8_t indice)
{
    if (indice >= NUM_FOTODIODOS) return false;

    if (impactos[indice])
    {
        impactos[indice] = false;  /* Limpia el flag una vez que main.c lo ha leído */
        return true;
    }
    return false;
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
