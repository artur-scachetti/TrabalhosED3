#ifndef FORN_H
#define FORN_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Exibe o valor calculado a partir dos bytes do arquivo.
 *
 * @param[in] arquivo Nome do arquivo binário a exibir.
 */
void BinarioNaTela(char *arquivo);

/**
 * @brief Lê uma string entre aspas ou um valor nulo.
 *
 * @param[out] str Vetor que recebe a string lida.
 */
void ScanQuoteString(char *str);
#endif