/**
  ******************************************************************************
  * file           : app.h
  * brief          : Application: B1 (PC13) toggles LD2 (PA5) in EXTI interrupt,
  *                  press counter is sent over USART2 (ST-LINK VCP) every 1 s.
  ******************************************************************************
  */
#ifndef APP_H
#define APP_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Configure LD2, B1 (EXTI13) and USART2. Returns 0 on success. */
int app_init(void);

/* Main loop step - never returns. */
void app_run(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* APP_H */
