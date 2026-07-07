/* Imports the declarations provided by "system_config.h". */
#include "system_config.h"

/* Declares g_system_config to store data required by the surrounding operation. */
SystemConfig_t g_system_config;

/* Begins the SystemConfig_Init function, whose parameters and return type are shown in its signature. */
void SystemConfig_Init(void)
{
    g_system_config.sample_period_ms = 10U;  /* Updates g_system_config.sample_period_ms with 10U so later code observes the new value. */
    g_system_config.impact_threshold_g = 2.8f;  /* Updates g_system_config.impact_threshold_g with 2.8f so later code observes the new value. */
    g_system_config.log_mode = LOG_MODE_NORMAL;  /* Updates g_system_config.log_mode with LOG_MODE_NORMAL so later code observes the new value. */
}
