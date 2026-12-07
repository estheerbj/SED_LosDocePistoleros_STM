/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "trigger.h"
#include "laser.h"
#include "lcd.h"
#include "fotodiodo.h"
#include "puntuacion.h"
#include "servo.h"
#include "tiempo.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum{
	REPOSO,
	JUGANDO,
	FIN
}EstadoPartida;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DEBOUNCE_INICIO_MS  50
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static EstadoPartida estado_partida = REPOSO;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static bool boton_inicio_pulsado(void);
static void iniciar_nueva_partida(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* Función auxiliar con detección de flanco y antirrebote para el botón de inicio (PA0) */
static bool boton_inicio_pulsado(void)
{
    static uint8_t  anterior = 0;
    static uint32_t t_ultimo = 0;
    uint8_t  actual = (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_SET) ? 1 : 0;
    uint32_t ahora  = HAL_GetTick();
    bool     evento = false;

    if (actual && !anterior && (ahora - t_ultimo) > 50U) {
        t_ultimo = ahora;
        evento   = true;
    }
    anterior = actual;
    return evento;
}

/* Prepara todos los módulos para arrancar una partida limpia */
static void iniciar_nueva_partida(void)
{
    trigger_reset();
    puntuacion_init();
    servo_reset();
    lcd_mostrar_balas(trigger_balas());
    lcd_mostrar_puntos(puntuacion_get_actual());
    tiempo_iniciar();
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_I2C3_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  laser_init();
  trigger_reset();
  lcd_init();
  fotodiodo_init();
  puntuacion_init();
  tiempo_init();
  servo_init();

  lcd_mostrar_balas(trigger_balas());
  lcd_mostrar_puntos(puntuacion_get_actual());
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  /* USER CODE END WHILE */

	  /* USER CODE BEGIN 3 */
	  switch (estado_partida)
	  {
	      case REPOSO:
	           /* LED verde fijo: esperando botón de inicio (PA0) */
	           HAL_GPIO_WritePin(GPIOD, LD1_Pin, GPIO_PIN_SET);
	           HAL_GPIO_WritePin(GPIOD, LD2_Pin | LD3_Pin, GPIO_PIN_RESET);

	           /* Descarta pulsaciones del gatillo mientras no haya empezado la partida */
	           (void)trigger_consume();

	            if (boton_inicio_pulsado()) {
	                iniciar_nueva_partida();
	                estado_partida = JUGANDO;
	            }
	            break;

	       case JUGANDO:
	            /* LED naranja encendido durante la partida */
	            HAL_GPIO_WritePin(GPIOD, LD2_Pin, GPIO_PIN_SET);
	            HAL_GPIO_WritePin(GPIOD, LD1_Pin | LD3_Pin, GPIO_PIN_RESET);

	            /* Cuenta atrás de 5 s por bala (resta 1 bala si se agota el tiempo) */
	            tiempo_update();

	            /* Disparo del jugador */
	            if (trigger_consume()) {
	                laser_pulso();
	                if (trigger_sin_balas()) {
	                    tiempo_detener();
	                 } else {
	                    tiempo_reiniciar();     /* Reinicia cuenta atrás a 05s para la siguiente bala */
	                 }
	            }

	            /* Lectura de impactos y actualización de puntuación y caída de botellas */
	            fotodiodo_update();           /* Descomentar cuando estén conectados los fotodiodos */
	            puntuacion_update();

	            for (uint8_t i = 0; i < NUM_SERVOS; i++) {
	                if (fotodiodo_impacto(i)) {
	                    servo_tumbar(i);
	                }
	            }

	            /* Transición a FIN cuando no quedan balas y ha terminado el último pulso láser */
	            if (trigger_sin_balas() && !laser_activo()) {
	                tiempo_detener();
	                estado_partida = FIN;
	            }
	            break;

	       case FIN:
	            /* LED rojo fijo: partida terminada */
	            HAL_GPIO_WritePin(GPIOD, LD3_Pin, GPIO_PIN_SET);
	            HAL_GPIO_WritePin(GPIOD, LD1_Pin | LD2_Pin, GPIO_PIN_RESET);

	            (void)trigger_consume();

	            /* Permite reiniciar una nueva partida al volver a pulsar PA0 */
	            if (boton_inicio_pulsado()) {
	                iniciar_nueva_partida();
	                estado_partida = JUGANDO;
	            }
	            break;
	   }

	   /* Tareas periféricas no bloqueantes (se ejecutan en cualquier estado) */
	   laser_update();
	   servo_update();

	   if (trigger_cambio()) {
	       lcd_mostrar_balas(trigger_balas());
	   }
	   if (puntuacion_cambio()) {
	       lcd_mostrar_puntos(puntuacion_get_actual());
	   }

	   lcd_update();
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 8;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    trigger_exti(GPIO_Pin);
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
