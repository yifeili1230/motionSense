/* Starts the include guard for COMMAND_PARSER_H. */
#ifndef COMMAND_PARSER_H
/* Defines the COMMAND_PARSER_H include-guard symbol. */
#define COMMAND_PARSER_H

/* Imports the declarations provided by <stdint.h>. */
#include <stdint.h>
/* Imports the declarations provided by <stdbool.h>. */
#include <stdbool.h>

/* Declares the CommandParser_ProcessLine interface for callers of this module. */
void CommandParser_ProcessLine(const char *line);

/* Ends the current conditional-compilation or include-guard section. */
#endif
