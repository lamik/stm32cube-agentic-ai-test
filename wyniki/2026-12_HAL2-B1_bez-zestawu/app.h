/**
  ******************************************************************************
  * file           : app.h
  * brief          : User application: B1 (PC13) toggles LD2 (PA5) in EXTI IRQ,
  *                  press counter is sent over USART2 (ST-LINK VCP) every 1 s.
  ******************************************************************************
  */
#ifndef APP_H
#define APP_H

#include "stm32_hal.h"
#include "mx_system.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

system_status_t app_init(void);
void app_process(void);

void EXTI13_IRQHandler(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* APP_H */
