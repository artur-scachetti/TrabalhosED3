#ifndef GEN_TOOLS
#define GEN_TOOLS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Avança sobre os bytes de preenchimento do arquivo.
 *
 * @param[in] arquivo Arquivo de entrada.
 * @param[in] quantidade Número de bytes a ignorar.
 */
void consume_trash(FILE* arquivo, int quantidade);

#endif