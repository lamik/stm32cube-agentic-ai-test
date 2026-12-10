/**
  ******************************************************************************
  * file           : app.c
  * brief          : User application (HAL2):
  *                  - B1 user button on PC13 -> EXTI13 interrupt toggles LD2 (PA5)
  *                  - every 1 s the number of presses is sent over USART2
  *                    (PA2 TX / PA3 RX, AF7, ST-LINK virtual COM port, 115200 8N1)
  ******************************************************************************
  */
#include "app.h"
#include <stdio.h>

/* Board mapping (NUCLEO-C562RE) ---------------------------------------------*/
#define LD2_PORT              HAL_GPIOA
#define LD2_PIN               HAL_GPIO_PIN_5

#define B1_PORT               HAL_GPIOC
#define B1_PIN                HAL_GPIO_PIN_13
#define B1_EXTI_LINE          HAL_EXTI_LINE_13
#define B1_EXTI_PORT          HAL_EXTI_GPIOC
/* B1 drives PC13 high when pressed (external pull-down on the board).
   If your board revision is active-low, change to HAL_EXTI_TRIGGER_FALLING. */
#define B1_PRESS_TRIGGER      HAL_EXTI_TRIGGER_RISING

#define VCP_UART              HAL_UART2
#define VCP_BAUDRATE          115200U

#define BUTTON_DEBOUNCE_MS    50U
#define REPORT_PERIOD_MS      1000U
#define UART_TX_TIMEOUT_MS    100U

/* Private variables ---------------------------------------------------------*/
static hal_exti_handle_t hexti_b1;
static hal_uart_handle_t huart_vcp;

static volatile uint32_t press_count;
static volatile uint32_t last_press_tick;

/* Private functions ---------------------------------------------------------*/
static system_status_t app_gpio_init(void)
{
  hal_gpio_config_t gpio_config;

  HAL_RCC_GPIOA_EnableClock();
  HAL_RCC_GPIOC_EnableClock();

  /* LD2: push-pull output, off at start */
  gpio_config.mode        = HAL_GPIO_MODE_OUTPUT;
  gpio_config.pull        = HAL_GPIO_PULL_NO;
  gpio_config.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  gpio_config.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  gpio_config.alternate   = HAL_GPIO_AF_0;
  gpio_config.init_state  = HAL_GPIO_PIN_RESET;
  if (HAL_GPIO_Init(LD2_PORT, LD2_PIN, &gpio_config) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  /* B1: input, board provides the external resistor */
  gpio_config.mode        = HAL_GPIO_MODE_INPUT;
  gpio_config.pull        = HAL_GPIO_PULL_NO;
  if (HAL_GPIO_Init(B1_PORT, B1_PIN, &gpio_config) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  /* USART2 TX/RX on PA2/PA3, AF7 */
  gpio_config.mode        = HAL_GPIO_MODE_ALTERNATE;
  gpio_config.pull        = HAL_GPIO_PULL_NO;
  gpio_config.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  gpio_config.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  gpio_config.alternate   = HAL_GPIO_AF_7;
  if (HAL_GPIO_Init(HAL_GPIOA, HAL_GPIO_PIN_2 | HAL_GPIO_PIN_3, &gpio_config) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  return SYSTEM_OK;
}

static system_status_t app_exti_init(void)
{
  hal_exti_config_t exti_config;

  if (HAL_EXTI_Init(&hexti_b1, B1_EXTI_LINE) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  exti_config.trigger   = B1_PRESS_TRIGGER;
  exti_config.gpio_port = B1_EXTI_PORT;
  if (HAL_EXTI_SetConfig(&hexti_b1, &exti_config) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  HAL_CORTEX_NVIC_SetPriority(EXTI13_IRQn, HAL_CORTEX_NVIC_PREEMP_PRIORITY_5, HAL_CORTEX_NVIC_SUB_PRIORITY_0);
  HAL_CORTEX_NVIC_EnableIRQ(EXTI13_IRQn);

  if (HAL_EXTI_Enable(&hexti_b1, HAL_EXTI_MODE_INTERRUPT) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  return SYSTEM_OK;
}

static system_status_t app_uart_init(void)
{
  hal_uart_config_t uart_config;

  /* Peripheral clock gating is not done by HAL_UART_Init (USE_HAL_UART_CLK_ENABLE_MODEL = NO) */
  HAL_RCC_USART2_EnableClock();
  if (HAL_RCC_USART2_SetKernelClkSource(HAL_RCC_USART2_CLK_SRC_PCLK1) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  if (HAL_UART_Init(&huart_vcp, VCP_UART) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  uart_config.baud_rate        = VCP_BAUDRATE;
  uart_config.clock_prescaler  = HAL_UART_PRESCALER_DIV1;
  uart_config.word_length      = HAL_UART_WORD_LENGTH_8_BIT;
  uart_config.stop_bits        = HAL_UART_STOP_BIT_1;
  uart_config.parity           = HAL_UART_PARITY_NONE;
  uart_config.direction        = HAL_UART_DIRECTION_TX_RX;
  uart_config.hw_flow_ctl      = HAL_UART_HW_CONTROL_NONE;
  uart_config.oversampling     = HAL_UART_OVERSAMPLING_16;
  uart_config.one_bit_sampling = HAL_UART_ONE_BIT_SAMPLE_DISABLE;
  if (HAL_UART_SetConfig(&huart_vcp, &uart_config) != HAL_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  return SYSTEM_OK;
}

/* Exported functions --------------------------------------------------------*/
system_status_t app_init(void)
{
  system_status_t status = app_gpio_init();

  if (status == SYSTEM_OK)
  {
    status = app_uart_init();
  }
  if (status == SYSTEM_OK)
  {
    status = app_exti_init();
  }
  return status;
}

void app_process(void)
{
  static uint32_t last_report_tick;
  char msg[48];

  if ((HAL_GetTick() - last_report_tick) >= REPORT_PERIOD_MS)
  {
    last_report_tick += REPORT_PERIOD_MS;

    /* 32-bit aligned read is atomic on Cortex-M */
    uint32_t count = press_count;
    int len = snprintf(msg, sizeof(msg), "Presses: %lu\r\n", (unsigned long)count);
    if (len > 0)
    {
      (void)HAL_UART_Transmit(&huart_vcp, msg, (uint32_t)len, UART_TX_TIMEOUT_MS);
    }
  }
}

/* Interrupt handling --------------------------------------------------------*/
void EXTI13_IRQHandler(void)
{
  HAL_EXTI_IRQHandler(&hexti_b1);
}

/* Overrides the __WEAK default (USE_HAL_EXTI_REGISTER_CALLBACKS = 0) */
void HAL_EXTI_TriggerCallback(hal_exti_handle_t *hexti, hal_exti_trigger_t trigger)
{
  (void)trigger;

  if (hexti == &hexti_b1)
  {
    uint32_t now = HAL_GetTick();

    /* Simple debounce: ignore edges closer than BUTTON_DEBOUNCE_MS to the last accepted press */
    if ((now - last_press_tick) >= BUTTON_DEBOUNCE_MS)
    {
      last_press_tick = now;
      press_count++;
      HAL_GPIO_TogglePin(LD2_PORT, LD2_PIN);
    }
  }
}
