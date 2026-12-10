/**
  ******************************************************************************
  * file           : app.c
  * brief          : Application: B1 (PC13) toggles LD2 (PA5) in EXTI interrupt,
  *                  press counter is sent over USART2 (ST-LINK VCP) every 1 s.
  *
  *                  Peripherals not present in the CubeMX2 configuration
  *                  (USART2, EXTI13, PA5, PC13) are configured here with the
  *                  HAL GPIO/RCC/CORTEX API and header-only LL drivers, so the
  *                  generated code stays untouched.
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include <stdint.h>

#include "app.h"
#include "main.h"
#include "stm32c5xx_ll_exti.h"
#include "stm32c5xx_ll_usart.h"

/* Private define ------------------------------------------------------------*/
/* LD2 - green user LED */
#define LD2_PORT                HAL_GPIOA
#define LD2_PIN                 HAL_GPIO_PIN_5

/* B1 - user button */
#define B1_PORT                 HAL_GPIOC
#define B1_PIN                  HAL_GPIO_PIN_13
#define B1_EXTI_LINE            LL_EXTI_LINE_13
#define B1_EXTI_PORT            LL_EXTI_GPIO_PORTC
#define B1_EXTI_GPIO_LINE       LL_EXTI_GPIO_LINE13
#define B1_EXTI_IRQN            EXTI13_IRQn

/* Logic level of PC13 when B1 is pressed.
 * Set to 1 if the board revision has B1 active-high (pull-down to GND). */
#define B1_ACTIVE_HIGH          0

/* Button must be seen released this long before the next press is accepted */
#define B1_DEBOUNCE_MS          50U

/* USART2 on PA2 (TX) / PA3 (RX), AF7 - ST-LINK virtual COM port */
#define VCP_USART               USART2
#define VCP_PORT                HAL_GPIOA
#define VCP_TX_PIN              HAL_GPIO_PIN_2
#define VCP_RX_PIN              HAL_GPIO_PIN_3
#define VCP_BAUDRATE            115200U

#define REPORT_PERIOD_MS        1000U

/* Private variables ---------------------------------------------------------*/
static volatile uint32_t press_count;
static volatile bool     button_armed;

/* Private functions prototype -----------------------------------------------*/
static int  led_init(void);
static int  button_init(void);
static int  vcp_init(void);
static void vcp_write(const char *p_str);
static void vcp_write_u32(uint32_t value);
static bool button_is_released(void);
static void button_rearm_poll(void);

/* Exported functions --------------------------------------------------------*/
int app_init(void)
{
  if (led_init() != 0)
  {
    return -1;
  }

  if (vcp_init() != 0)
  {
    return -1;
  }

  if (button_init() != 0)
  {
    return -1;
  }

  vcp_write("\r\nNUCLEO-C562RE: B1 -> LD2, press counter every 1 s\r\n");
  return 0;
}

void app_run(void)
{
  uint32_t last_report = HAL_GetTick();

  while (1)
  {
    button_rearm_poll();

    uint32_t now = HAL_GetTick();
    if ((now - last_report) >= REPORT_PERIOD_MS)
    {
      last_report += REPORT_PERIOD_MS;

      /* 32-bit aligned read is atomic on Cortex-M */
      uint32_t count = press_count;

      vcp_write("presses: ");
      vcp_write_u32(count);
      vcp_write("\r\n");
    }
  }
}

/**
  * brief: EXTI line 13 interrupt (B1). Toggles LD2 and counts the press.
  *        The line is disabled until the button is released and stable
  *        (re-armed from the main loop) - this filters contact bounce.
  */
void EXTI13_IRQHandler(void)
{
#if B1_ACTIVE_HIGH
  LL_EXTI_ClearRisingFlag_0_31(B1_EXTI_LINE);
#else
  LL_EXTI_ClearFallingFlag_0_31(B1_EXTI_LINE);
#endif

  if (button_armed)
  {
    button_armed = false;
    LL_EXTI_DisableIT_0_31(B1_EXTI_LINE);

    HAL_GPIO_TogglePin(LD2_PORT, LD2_PIN);
    press_count++;
  }
}

/* Private functions ---------------------------------------------------------*/
static int led_init(void)
{
  hal_gpio_config_t cfg = {0};

  HAL_RCC_GPIOA_EnableClock();

  cfg.mode        = HAL_GPIO_MODE_OUTPUT;
  cfg.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  cfg.pull        = HAL_GPIO_PULL_NO;
  cfg.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  cfg.init_state  = HAL_GPIO_PIN_RESET;

  return (HAL_GPIO_Init(LD2_PORT, LD2_PIN, &cfg) == HAL_OK) ? 0 : -1;
}

static int button_init(void)
{
  hal_gpio_config_t cfg = {0};

  HAL_RCC_GPIOC_EnableClock();

  /* External pull resistor is fitted on the board */
  cfg.mode = HAL_GPIO_MODE_INPUT;
  cfg.pull = HAL_GPIO_PULL_NO;
  if (HAL_GPIO_Init(B1_PORT, B1_PIN, &cfg) != HAL_OK)
  {
    return -1;
  }

  /* PC13 -> EXTI13, edge on press */
  LL_EXTI_SetEXTISource(B1_EXTI_PORT, B1_EXTI_GPIO_LINE);
#if B1_ACTIVE_HIGH
  LL_EXTI_DisableFallingTrig_0_31(B1_EXTI_LINE);
  LL_EXTI_EnableRisingTrig_0_31(B1_EXTI_LINE);
#else
  LL_EXTI_DisableRisingTrig_0_31(B1_EXTI_LINE);
  LL_EXTI_EnableFallingTrig_0_31(B1_EXTI_LINE);
#endif
  LL_EXTI_ClearRisingFlag_0_31(B1_EXTI_LINE);
  LL_EXTI_ClearFallingFlag_0_31(B1_EXTI_LINE);

  /* Interrupt line stays disabled until the main loop sees B1 released */
  button_armed = false;
  LL_EXTI_DisableIT_0_31(B1_EXTI_LINE);

  HAL_CORTEX_NVIC_SetPriority(B1_EXTI_IRQN, HAL_CORTEX_NVIC_PREEMP_PRIORITY_5,
                              HAL_CORTEX_NVIC_SUB_PRIORITY_0);
  HAL_CORTEX_NVIC_EnableIRQ(B1_EXTI_IRQN);

  return 0;
}

static bool button_is_released(void)
{
  hal_gpio_pin_state_t state = HAL_GPIO_ReadPin(B1_PORT, B1_PIN);
#if B1_ACTIVE_HIGH
  return (state == HAL_GPIO_PIN_RESET);
#else
  return (state == HAL_GPIO_PIN_SET);
#endif
}

/* Re-enable the button interrupt once B1 has been released for B1_DEBOUNCE_MS */
static void button_rearm_poll(void)
{
  static bool     release_seen;
  static uint32_t release_since;

  if (button_armed)
  {
    return;
  }

  if (!button_is_released())
  {
    release_seen = false;
    return;
  }

  uint32_t now = HAL_GetTick();
  if (!release_seen)
  {
    release_seen  = true;
    release_since = now;
  }
  else if ((now - release_since) >= B1_DEBOUNCE_MS)
  {
    release_seen = false;
    LL_EXTI_ClearRisingFlag_0_31(B1_EXTI_LINE);
    LL_EXTI_ClearFallingFlag_0_31(B1_EXTI_LINE);
    button_armed = true;
    LL_EXTI_EnableIT_0_31(B1_EXTI_LINE);
  }
}

static int vcp_init(void)
{
  hal_gpio_config_t cfg = {0};

  HAL_RCC_GPIOA_EnableClock();
  HAL_RCC_USART2_EnableClock();

  cfg.mode        = HAL_GPIO_MODE_ALTERNATE;
  cfg.speed       = HAL_GPIO_SPEED_FREQ_LOW;
  cfg.pull        = HAL_GPIO_PULL_UP;
  cfg.output_type = HAL_GPIO_OUTPUT_PUSHPULL;
  cfg.alternate   = HAL_GPIO_AF_7;
  if (HAL_GPIO_Init(VCP_PORT, VCP_TX_PIN | VCP_RX_PIN, &cfg) != HAL_OK)
  {
    return -1;
  }

  uint32_t usart_clk = HAL_RCC_USART2_GetKernelClkFreq();
  if (usart_clk == 0U)
  {
    return -1;
  }

  /* 115200 8N1, TX only */
  LL_USART_Disable(VCP_USART);
  LL_USART_ConfigCharacter(VCP_USART, LL_USART_DATAWIDTH_8_BIT, LL_USART_PARITY_NONE,
                           LL_USART_STOP_BIT_1);
  LL_USART_SetOverSampling(VCP_USART, LL_USART_OVERSAMPLING_16);
  LL_USART_SetPrescaler(VCP_USART, LL_USART_PRESCALER_DIV1);
  LL_USART_SetBaudRate(VCP_USART, usart_clk, LL_USART_PRESCALER_DIV1,
                       LL_USART_OVERSAMPLING_16, VCP_BAUDRATE);
  LL_USART_SetTransferDirection(VCP_USART, LL_USART_DIRECTION_TX);
  LL_USART_Enable(VCP_USART);

  uint32_t start = HAL_GetTick();
  while (LL_USART_IsActiveFlag_TEACK(VCP_USART) == 0U)
  {
    if ((HAL_GetTick() - start) > 10U)
    {
      return -1;
    }
  }

  return 0;
}

/* Blocking transmit: ~1 ms per 11 chars at 115200, fine for a 1 s report */
static void vcp_write(const char *p_str)
{
  while (*p_str != '\0')
  {
    while (LL_USART_IsActiveFlag_TXE_TXFNF(VCP_USART) == 0U)
    {
    }
    LL_USART_TransmitData8(VCP_USART, (uint8_t)*p_str);
    p_str++;
  }
}

static void vcp_write_u32(uint32_t value)
{
  char buf[11];
  uint32_t i = sizeof(buf) - 1U;

  buf[i] = '\0';
  do
  {
    i--;
    buf[i] = (char)('0' + (value % 10U));
    value /= 10U;
  } while (value != 0U);

  vcp_write(&buf[i]);
}
