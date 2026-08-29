#include "main.h"
#include "gpio.h"
#include "stm32l476xx.h"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_cortex.h"
#include "stm32l4xx_hal_gpio.h"
#include "stm32l4xx_nucleo.h"

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
// void LED_Init(Led_TypeDef Led);

/* Private user code ---------------------------------------------------------*/
void LED_Init(uint16_t pin, GPIO_TypeDef *port) {
  GPIO_InitTypeDef  GPIO_InitStruct = {0};

  // Enable clock
  // FIXME: I am not dynamic
  LED2_GPIO_CLK_ENABLE();

  GPIO_InitStruct.Pin = pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(port, &GPIO_InitStruct);
}

void LED_On(uint16_t pin, GPIO_TypeDef *port) {HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);}
void LED_Off(uint16_t pin, GPIO_TypeDef *port) {HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);}
void LED_Toggle(uint16_t pin, GPIO_TypeDef *port) {HAL_GPIO_TogglePin(port, pin);}

void BTN_Init(uint16_t pin, GPIO_TypeDef *port) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  // enable clock
  USER_BUTTON_GPIO_CLK_ENABLE();

  GPIO_InitStruct.Pin = pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(port, &GPIO_InitStruct);

  // Enable and set button EXTI interrupt to the lowest priority
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0x0F,0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

#define BUTTON_RELEASED 0U
#define BUTTON_PRESSED 1U

__IO uint32_t button_state = BUTTON_RELEASED;

typedef struct LED {
  uint16_t pin;
} LED_t;

#define NUM_LEDS  3
LED_t leds[NUM_LEDS] = {
  {GPIO_PIN_5}, 
  {GPIO_PIN_6}, 
  {GPIO_PIN_7},
};

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  /* Configure the system clock */
  SystemClock_Config();
  /* Initialize all configured peripherals */
  MX_GPIO_Init();

  BTN_Init(GPIO_PIN_13, GPIOC);

  for (int i = 0; i < NUM_LEDS; i++) {
    LED_Init(leds[i].pin, GPIOA);
  }
  

  __IO uint8_t btn_press_count = 0;
  __IO uint16_t target_led_pin = leds[btn_press_count].pin;

  while (1) {
    // button is pullup
    if (button_state == BUTTON_PRESSED) {
      button_state = BUTTON_RELEASED;
      btn_press_count++;
      LED_Off(target_led_pin, GPIOA);
      if (btn_press_count < NUM_LEDS) {
        target_led_pin = leds[btn_press_count].pin;
      } else {
        target_led_pin = leds[0].pin;
        btn_press_count = 0;
      }
    }
      LED_Toggle(target_led_pin, GPIOA);
      HAL_Delay(250);
  }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if(GPIO_Pin==GPIO_PIN_13) {
    button_state = BUTTON_PRESSED;
  }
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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
