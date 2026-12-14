/**
 * @file ordenationTools.h
 * @brief Funções usadas para ordenação dos dois tipos de arquivo.
 */
#ifndef ORD_TOOLS_H
#define ORD_TOOLS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "t1Tools.h"
#include "t2Tools.h"

/**
 * @brief Armazena um critério de ordenação da funcionalidade 15.
 */
typedef struct {
    int order;              /**< Prioridade da ordenação (1 a n) */
    char fieldName[100];    /**< Nome do campo de ordenação */
    int fieldMode;          /**< Código numérico obtido via t1/t2_get_search_mode */
} argsOrd;

/**
 * @brief Estrutura de Min-Heap (1-indexada) para registros do Trabalho 1.
 */
typedef struct {
    t1DataReg *data;      /**< Vetor 1-indexado de registros T1 */
    int size;            /**< Quantidade atual de elementos */
    int capacity;         /**< Capacidade alocada */
} t1MinHeap;

/**
 * @brief Estrutura de Min-Heap (1-indexada) para registros do Trabalho 2.
 */
typedef struct {
    t2DataReg *data;      /**< Vetor 1-indexado de registros T2 */
    int size;            /**< Quantidade atual de elementos */
    int capacity;         /**< Capacidade alocada */
} t2MinHeap;

/**
 * @brief Lê os critérios de ordenação informados.
 *
 * @param[in] n Quantidade de critérios a serem lidos.
 */
argsOrd* determineArgsOrd(int n);

/**
 * @brief Ordena o arquivo do T1 e grava o resultado.
 *
 * @param[in] arqEntrada Arquivo binário original.
 * @param[out] arqSaida Arquivo binário ordenado.
 * @param[in,out] args Critérios com modos de ordenação preenchidos.
 * @param[in] n Quantidade de critérios.
 */
int t1FileOrd(const char* arqEntrada, const char* arqSaida, argsOrd *args, int n);

/**
 * @brief Ordena o arquivo do T2 e grava o resultado.
 *
 * @param[in] arqEntrada Arquivo binário original.
 * @param[out] arqSaida Arquivo binário ordenado.
 * @param[in,out] args Critérios com modos de ordenação preenchidos.
 * @param[in] n Quantidade de critérios.
 */
int t2FileOrd(const char *arqEntrada, const char *arqSaida, argsOrd* args, int n);

#endif