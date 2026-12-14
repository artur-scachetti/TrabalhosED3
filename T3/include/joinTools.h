#ifndef JOIN_TOOLS_H
#define JOIN_TOOLS_H

#include "generalTools.h"
#include "t1Tools.h"
#include "t2Tools.h"

/**
 * @brief Lê o próximo registro ativo do T1.
 *
 * @param[out] reg Registro válido encontrado.
 * @param[in] fEntrada Arquivo de conexões a ser lido.
 */
int t1_read_next_valid(t1DataReg *reg, FILE *fEntrada);

/**
 * @brief Imprime os campos de conexão de um registro.
 *
 * @param[in] reg Registro do T1 a ser exibido.
 */
void print_t1_join_fields(const t1DataReg *reg);

/**
 * @brief Lê o próximo registro ativo do T2.
 *
 * @param[out] reg Registro válido encontrado.
 * @param[in] fEntrada Arquivo de PoPs a ser lido.
 */
int t2_read_next_valid(t2DataReg *reg, FILE *fEntrada);

/**
 * @brief Imprime os campos de identificação de um PoP.
 *
 * @param[in] reg Registro do T2 a ser exibido.
 */
void print_t2_join_fields(const t2DataReg *reg);

/**
 * @brief Realiza a junção cosequencial de arquivos ordenados.
 *
 * @param[in] fPoPs Arquivo de PoPs ordenado.
 * @param[in] fPopsConecta Arquivo de conexões ordenado.
 */
int cosequentialJoin(FILE *fPoPs, FILE *fPopsConecta);

#endif