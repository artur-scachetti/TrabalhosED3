/**
 * @file joinTools.h
 * @brief Funções usadas para realizar as junções.
 */
#ifndef JOIN_TOOLS_H
#define JOIN_TOOLS_H

#include "t1Tools.h"
#include "t2Tools.h"

/**
 * @brief Realiza a junção cosequencial de arquivos ordenados.
 *
 * @param[in] fPoPs Arquivo de PoPs ordenado.
 * @param[in] fPopsConecta Arquivo de conexões ordenado.
 */
int cosequentialJoin(FILE *fPoPs, FILE *fPopsConecta);

#endif