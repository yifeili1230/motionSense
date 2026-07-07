/* Starts the include guard for SYSTEM_CONFIG_H. */
#ifndef SYSTEM_CONFIG_H
/* Defines the SYSTEM_CONFIG_H include-guard symbol. */
#define SYSTEM_CONFIG_H

/* Imports the declarations provided by <stdint.h>. */
#include <stdint.h>

/* Begins an enumeration that gives readable names to the supported states. */
typedef enum
{
    LOG_MODE_NORMAL = 0,  /* Updates LOG_MODE_NORMAL with 0, so later code observes the new value. */
    LOG_MODE_SILENT,  /* Passes LOG_MODE_SILENT as the corresponding argument to the surrounding function call. */
    LOG_MODE_DEBUG  /* Passes LOG_MODE_DEBUG as the corresponding argument to the surrounding function call. */
} LogMode_t;  /* Closes the declaration and exposes it through the LogMode_t type name. */

/* Begins a structure that groups related data into one strongly typed object. */
typedef struct
{
    uint32_t sample_period_ms;  /* Declares sample_period_ms to store data required by the surrounding operation. */
    float impact_threshold_g;  /* Declares impact_threshold_g to store data required by the surrounding operation. */
    LogMode_t log_mode;  /* Declares log_mode to store data required by the surrounding operation. */
} SystemConfig_t;  /* Closes the declaration and exposes it through the SystemConfig_t type name. */

/* Declares g_system_config to store data required by the surrounding operation. */
extern SystemConfig_t g_system_config;

/* Declares the SystemConfig_Init interface for callers of this module. */
void SystemConfig_Init(void);

/* Ends the current conditional-compilation or include-guard section. */
#endif
