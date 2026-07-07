/* Imports the declarations provided by "command_parser.h". */
#include "command_parser.h"
/* Imports the declarations provided by "system_config.h". */
#include "system_config.h"
/* Imports the declarations provided by "main.h". */
#include "main.h"
/* Imports the declarations provided by "uart_console.h". */
#include "uart_console.h"

/* Imports the declarations provided by <stdio.h>. */
#include <stdio.h>
/* Imports the declarations provided by <string.h>. */
#include <string.h>
/* Imports the declarations provided by <stdlib.h>. */
#include <stdlib.h>

/* Begins the CommandParser_Send function, whose parameters and return type are shown in its signature. */
static void CommandParser_Send(const char *msg)
{
    Console_SendBlocking(msg);  /* Calls Console_SendBlocking to perform this step of the operation. */
}

/* Begins the CommandParser_ProcessLine function, whose parameters and return type are shown in its signature. */
void CommandParser_ProcessLine(const char *line)
{
    char msg[128];  /* Declares msg to store the bounded buffer used to assemble an outgoing console message. */

    if (line == NULL)  /* Checks line == NULL before executing the guarded operation. */
    {
        return;  /* Returns control to the caller. */
    }

    if (strcmp(line, "help") == 0)  /* Checks strcmp(line, "help") == 0 before executing the guarded operation. */
    {
        CommandParser_Send(  /* Invokes CommandParser_Send to perform this step of the operation. */
            "Commands:\r\n"  /* Adds this literal text to the complete output message. */
            "help\r\n"  /* Adds this literal text to the complete output message. */
            "status\r\n"  /* Adds this literal text to the complete output message. */
            "rate <Hz>\r\n"  /* Adds this literal text to the complete output message. */
            "threshold <g>\r\n"  /* Adds this literal text to the complete output message. */
        );  /* Completes the multiline function call and applies its returned result as shown. */
    }
    else if (strcmp(line, "status") == 0)  /* Checks the next condition, strcmp(line, "status") == 0, when earlier branches did not match. */
    {
        (void)snprintf(  /* Calls snprintf and explicitly documents that its return value is intentionally ignored. */
            msg,  /* Passes msg as the corresponding argument to the surrounding function call. */
            sizeof(msg),  /* Invokes sizeof to perform this step of the operation. */
            "Sample Period: %lu ms\r\nImpact Threshold: %.2f g\r\n",  /* Defines the text and conversion fields used to format the output message. */
            (unsigned long)g_system_config.sample_period_ms,  /* Passes the converted value (unsigned long)g_system_config.sample_period_ms to the surrounding function call. */
            (double)g_system_config.impact_threshold_g  /* Passes the converted value (double)g_system_config.impact_threshold_g to the surrounding function call. */
        );  /* Completes the multiline function call and applies its returned result as shown. */
        CommandParser_Send(msg);  /* Calls CommandParser_Send to perform this step of the operation. */
    }
    else if (strncmp(line, "rate ", 5U) == 0)  /* Checks the next condition, strncmp(line, "rate ", 5U) == 0, when earlier branches did not match. */
    {
        char *end = NULL;  /* Receives the first character not consumed by integer parsing. */
        long hz = strtol(line + 5, &end, 10);  /* Declares hz to store data required by the surrounding operation. */

        if ((end != (line + 5)) && (*end == '\0') && (hz >= 1L) && (hz <= 200L))
        {
            g_system_config.sample_period_ms = 1000U / (uint32_t)hz;  /* Updates g_system_config.sample_period_ms with 1000U / (uint32_t)hz so later code observes the new value. */

            (void)snprintf(  /* Calls snprintf and explicitly documents that its return value is intentionally ignored. */
                msg,  /* Passes msg as the corresponding argument to the surrounding function call. */
                sizeof(msg),  /* Invokes sizeof to perform this step of the operation. */
                "Sampling rate set to %ld Hz\r\n",  /* Defines the text and conversion fields used to format the output message. */
                hz  /* Passes hz as the corresponding argument to the surrounding function call. */
            );  /* Completes the multiline function call and applies its returned result as shown. */
            CommandParser_Send(msg);  /* Calls CommandParser_Send to perform this step of the operation. */
        }
        else
        {
            CommandParser_Send("Invalid rate. Use 1-200 Hz.\r\n");  /* Calls CommandParser_Send to perform this step of the operation. */
        }
    }
    else if (strncmp(line, "threshold ", 10U) == 0)  /* Checks the next condition, strncmp(line, "threshold ", 10U) == 0, when earlier branches did not match. */
    {
        char *end = NULL;  /* Receives the first character not consumed by floating-point parsing. */
        float threshold = strtof(line + 10, &end);  /* Declares threshold to store data required by the surrounding operation. */

        if ((end != (line + 10)) && (*end == '\0') &&
            (threshold > 0.5f) && (threshold < 10.0f))
        {
            g_system_config.impact_threshold_g = threshold;  /* Updates g_system_config.impact_threshold_g with threshold so later code observes the new value. */

            (void)snprintf(  /* Calls snprintf and explicitly documents that its return value is intentionally ignored. */
                msg,  /* Passes msg as the corresponding argument to the surrounding function call. */
                sizeof(msg),  /* Invokes sizeof to perform this step of the operation. */
                "Threshold set to %.2f g\r\n",  /* Defines the text and conversion fields used to format the output message. */
                (double)threshold  /* Passes the converted value (double)threshold to the surrounding function call. */
            );  /* Completes the multiline function call and applies its returned result as shown. */
            CommandParser_Send(msg);  /* Calls CommandParser_Send to perform this step of the operation. */
        }
        else
        {
            CommandParser_Send("Invalid threshold. Use 0.5-10.0 g.\r\n");  /* Calls CommandParser_Send to perform this step of the operation. */
        }
    }
    else
    {
        CommandParser_Send("Unknown command. Type help.\r\n");  /* Calls CommandParser_Send to perform this step of the operation. */
    }
}
