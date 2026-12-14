#ifndef GEN_TOOLS
#define GEN_TOOLS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Avança sobre bytes de preenchimento sem tratá-los como registros. */
void consume_trash(FILE* arquivo, int quantidade);

#endif