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
#include <stdbool.h>
#include "trigger.h"
#include "laser.h"
#include "lcd.h"
#include "fotodiodo.h"
#include "puntuacion.h"
#include "servo.h"
#include "tiempo.h"
#include "zumbador.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum {
    ESTADO_INICIO = 0,
    ESTADO_JUGANDO,
    ESTADO_FIN_PARTIDA,
    ESTADO_REINICIO
} EstadoJuego_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define TIEMPO_ESPERA_REINICIO_MS  2000
#define TIEMPO_CARTEL_REINICIO_MS  1500
#define DEBOUNCE_BOTON_AZUL_MS     50
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static EstadoJuego_t estado_actual = ESTADO_INICIO;
static bool          estado_nuevo  = true;
static uint32_t      t_estado_ms   = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void cambiar_estado(EstadoJuego_t nuevo);
static bool boton_azul_pulsado(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static void cambiar_estado(EstadoJuego_t nuevo)
{
    estado_actual = nuevo;
    estado_nuevo  = true;
    t_estado_ms   = HAL_GetTick();
}

static bool boton_azul_pulsado(void)
{
    static uint8_t  anterior = 0U;
    static uint32_t t_ultimo = 0U;
    uint8_t  actual = (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET) ? 1U : 0U;
    uint32_t ahora  = HAL_GetTick();
    bool     evento = false;

    if (actual && !anterior && (ahora - t_ultimo) >= DEBOUNCE_BOTON_AZUL_MS)
    {
        t_ultimo = ahora;
        evento   = true;
    }
    anterior = actual;
    return evento;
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
  MX_TIM9_Init();
  /* USER CODE BEGIN 2 */
  laser_init();
  trigger_reset();
  lcd_init();
  fotodiodo_init();
  puntuacion_init();
  tiempo_init();
  servo_init();
  zumbador_init();

  cambiar_estado(ESTADO_INICIO);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    uint32_t ahora = HAL_GetTick();

    /* Actualización continua de periféricos no bloqueantes */
    lcd_update();
    laser_update();
    fotodiodo_update();
    servo_update();
    zumbador_update();

    /* Botón azul (PA0): muestra REINICIO PARTIDA y vuelve al estado inicial */
    if ((estado_actual != ESTADO_REINICIO) && boton_azul_pulsado())
    {
         cambiar_estado(ESTADO_REINICIO);
    }

    switch (estado_actual)
    {
        case ESTADO_INICIO:
            if (estado_nuevo)
            {
                estado_nuevo = false;
                HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_RESET); /* Apaga LED rojo */
                trigger_reset();
                puntuacion_init();
                tiempo_init();

                lcd_mostrar_puntos(puntuacion_get_actual());
                lcd_mostrar_balas(trigger_balas());

                /* Si no venía sonando ya desde ESTADO_REINICIO, inicia la Cantina */
                if (!zumbador_cantina_activa())
                {
                    zumbador_cantina();
                }

                /* Limpia posibles impactos residuales antes de empezar */
                for (uint8_t i = 0; i < NUM_SERVOS; i++)
                {
                    (void)fotodiodo_impacto(i);
                }
            }

            /* Pulsa el gatillo una vez para iniciar la partida */
            if (trigger_consume())
            {
                cambiar_estado(ESTADO_JUGANDO);
            }
            break;

        case ESTADO_JUGANDO:
            if (estado_nuevo)
            {
                estado_nuevo = false;
                zumbador_apagar(); /* Quita la música al empezar a jugar */
                HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_RESET);
                trigger_reset();
                puntuacion_init();
                lcd_mostrar_puntos(puntuacion_get_actual());
                lcd_mostrar_balas(trigger_balas());
                tiempo_iniciar();
            }

            /* Cuenta atrás de 5 s por bala */
            tiempo_update();

            if (trigger_consume())
            {
                laser_pulso();
                zumbador_disparo(); /* Sonido de disparo retro en cada disparo */
                if (trigger_sin_balas()) {
                    tiempo_detener();
                } else {
                    tiempo_reiniciar();
                }
            }

            /* 2. Comprobación de impactos y tumbado de dianas */
            for (uint8_t i = 0; i < NUM_SERVOS; i++)
            {
                if (fotodiodo_impacto(i))
                {
                    servo_tumbar(i);
                }
            }

            /* 3. Lógica de puntuación y actualización selectiva del LCD */
            puntuacion_update();

            if (trigger_cambio())
            {
                lcd_mostrar_balas(trigger_balas());
            }

            if (puntuacion_cambio())
            {
                lcd_mostrar_puntos(puntuacion_get_actual());
            }

            /* 4. Transición a fin de partida al agotar munición y terminar el pulso */
            if (tiempo_agotado() || (trigger_sin_balas() && !laser_activo()))
            {
                tiempo_detener();
                cambiar_estado(ESTADO_FIN_PARTIDA);
            }
            break;

        case ESTADO_FIN_PARTIDA:
            if (estado_nuevo)
            {
                estado_nuevo = false;
                tiempo_detener();
                HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET); /* LED rojo encendido */
                lcd_mostrar_fin();
                lcd_mostrar_puntos(puntuacion_get_actual());
                zumbador_fin_partida(); /* Música de fin de partida */
            }

            (void)trigger_consume();

            if ((ahora - t_estado_ms) >= 10000U)
            {
                cambiar_estado(ESTADO_INICIO);
            }
            break;

        case ESTADO_REINICIO:
            if (estado_nuevo)
            {
                estado_nuevo = false;
                tiempo_detener();
                HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_RESET);
                lcd_mostrar_reinicio();
                zumbador_cantina(); /* Misma canción que en ESTADO_INICIO */
            }

            (void)trigger_consume();

            if ((ahora - t_estado_ms) >= TIEMPO_CARTEL_REINICIO_MS)
            {
                cambiar_estado(ESTADO_INICIO);
            }
            break;

        default:
            cambiar_estado(ESTADO_INICIO);
            break;
    }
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
