/* Starts the include guard for UART_CONSOLE_H. */
#ifndef UART_CONSOLE_H
/* Defines the UART_CONSOLE_H include-guard symbol. */
#define UART_CONSOLE_H

/* Imports the declarations provided by "stm32f4xx_hal.h". */
#include "stm32f4xx_hal.h"
/* Imports the declarations provided by "cmsis_os.h". */
#include "cmsis_os.h"
/* Imports the declarations provided by <stdint.h>. */
#include <stdint.h>

/* Declares the Console_Init interface for callers of this module. */
void Console_Init(UART_HandleTypeDef *huart);
/* Declares the Console_SetMutex interface for callers of this module. */
void Console_SetMutex(osMutexId_t mutex);
/* Declares the Console_SetTxDoneSemaphore interface for callers of this module. */
void Console_SetTxDoneSemaphore(osSemaphoreId_t sem);

/* Declares the Console_SendBlocking interface for callers of this module. */
void Console_SendBlocking(const char *msg);
/* Declares the Console_SendDMA interface for callers of this module. */
void Console_SendDMA(const char *msg);

/* Ends the current conditional-compilation or include-guard section. */
#endif
