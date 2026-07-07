/* Imports the declarations provided by "uart_console.h". */
#include "uart_console.h"
/* Imports the declarations provided by <string.h>. */
#include <string.h>

/* Stores the UART instance used by both blocking and DMA console transmissions. */
static UART_HandleTypeDef *console_uart = NULL;
/* Declares uart_mutex to store data required by the surrounding operation. */
static osMutexId_t uart_mutex = NULL;
/* Declares tx_done_sem to store data required by the surrounding operation. */
static osSemaphoreId_t tx_done_sem = NULL;

/* Begins the Console_Init function, whose parameters and return type are shown in its signature. */
void Console_Init(UART_HandleTypeDef *huart)
{
    console_uart = huart;  /* Updates console_uart with huart so later code observes the new value. */
}

/* Begins the Console_SetMutex function, whose parameters and return type are shown in its signature. */
void Console_SetMutex(osMutexId_t mutex)
{
    uart_mutex = mutex;  /* Updates uart_mutex with mutex so later code observes the new value. */
}

/* Begins the Console_SetTxDoneSemaphore function, whose parameters and return type are shown in its signature. */
void Console_SetTxDoneSemaphore(osSemaphoreId_t sem)
{
    tx_done_sem = sem;  /* Updates tx_done_sem with sem so later code observes the new value. */
}

/* Begins the Console_SendBlocking function, whose parameters and return type are shown in its signature. */
void Console_SendBlocking(const char *msg)
{
    if ((console_uart == NULL) || (msg == NULL))  /* Checks (console_uart == NULL) || (msg == NULL) before executing the guarded operation. */
    {
        return;  /* Returns control to the caller. */
    }

    if (uart_mutex != NULL)  /* Checks uart_mutex != NULL before executing the guarded operation. */
    {
        (void)osMutexAcquire(uart_mutex, osWaitForever);  /* Calls osMutexAcquire and explicitly documents that its return value is intentionally ignored. */
    }

    (void)HAL_UART_Transmit(  /* Calls HAL_UART_Transmit and explicitly documents that its return value is intentionally ignored. */
        console_uart,  /* Passes console_uart as the corresponding argument to the surrounding function call. */
        (const uint8_t *)msg,  /* Passes the converted value (const uint8_t *)msg to the surrounding function call. */
        (uint16_t)strlen(msg),  /* Passes the converted value (uint16_t)strlen(msg) to the surrounding function call. */
        HAL_MAX_DELAY  /* Passes HAL_MAX_DELAY as the corresponding argument to the surrounding function call. */
    );  /* Completes the multiline function call and applies its returned result as shown. */

    if (uart_mutex != NULL)  /* Checks uart_mutex != NULL before executing the guarded operation. */
    {
        (void)osMutexRelease(uart_mutex);  /* Calls osMutexRelease and explicitly documents that its return value is intentionally ignored. */
    }
}

/* Begins the Console_SendDMA function, whose parameters and return type are shown in its signature. */
void Console_SendDMA(const char *msg)
{
    if ((console_uart == NULL) || (msg == NULL) || (tx_done_sem == NULL))
    {
        return;  /* Returns control to the caller. */
    }

    if (uart_mutex != NULL)  /* Checks uart_mutex != NULL before executing the guarded operation. */
    {
        (void)osMutexAcquire(uart_mutex, osWaitForever);  /* Calls osMutexAcquire and explicitly documents that its return value is intentionally ignored. */
    }

    (void)osSemaphoreAcquire(tx_done_sem, osWaitForever);  /* Calls osSemaphoreAcquire and explicitly documents that its return value is intentionally ignored. */

    if (HAL_UART_Transmit_DMA(
            console_uart,  /* Passes console_uart as the corresponding argument to the surrounding function call. */
            (const uint8_t *)msg,  /* Passes the converted value (const uint8_t *)msg to the surrounding function call. */
            (uint16_t)strlen(msg)  /* Passes the converted value (uint16_t)strlen(msg) to the surrounding function call. */
        ) == HAL_OK)  /* Updates ) with  so later code observes the new value. */
    {
        (void)osSemaphoreAcquire(tx_done_sem, osWaitForever);  /* Calls osSemaphoreAcquire and explicitly documents that its return value is intentionally ignored. */
        (void)osSemaphoreRelease(tx_done_sem);  /* Calls osSemaphoreRelease and explicitly documents that its return value is intentionally ignored. */
    }
    else
    {
        (void)osSemaphoreRelease(tx_done_sem);  /* Calls osSemaphoreRelease and explicitly documents that its return value is intentionally ignored. */
    }

    if (uart_mutex != NULL)  /* Checks uart_mutex != NULL before executing the guarded operation. */
    {
        (void)osMutexRelease(uart_mutex);  /* Calls osMutexRelease and explicitly documents that its return value is intentionally ignored. */
    }
}
