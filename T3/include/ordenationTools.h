#ifndef ORD_TOOLS_H
#define ORD_TOOLS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "generalTools.h"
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
 * @brief Compara dois inteiros considerando valores nulos.
 *
 * @param[in] a Primeiro valor.
 * @param[in] b Segundo valor.
 */
int intCmp(int a, int b);

/**
 * @brief Compara dois caracteres considerando valores nulos.
 *
 * @param[in] a Primeiro caractere.
 * @param[in] b Segundo caractere.
 */
int charCmp(const char a, const char b);

/**
 * @brief Compara duas strings considerando valores nulos.
 *
 * @param[in] a Primeira string.
 * @param[in] b Segunda string.
 */
int strCmp(const char* a, const char* b);

/**
 * @brief Compara duas siglas considerando valores nulos.
 *
 * @param[in] a Primeira sigla.
 * @param[in] b Segunda sigla.
 */
int abbCmp(const char a[2], const char b[2]);

/**
 * @brief Lê os critérios de ordenação informados.
 *
 * @param[in] n Quantidade de critérios a serem lidos.
 */
argsOrd* determineArgsOrd(int n);

/**
 * @brief Identifica o campo de ordenação do T1.
 *
 * @param[in] nomeCampo Nome do campo a identificar.
 */
int t1_get_search_mode(char* nomeCampo);

/**
 * @brief Cria uma Min-Heap para registros do T1.
 *
 * @param[in] capacity Capacidade inicial da heap.
 */
t1MinHeap* t1_min_heap_create(int capacity);

/**
 * @brief Insere um registro na Min-Heap do T1.
 *
 * @param[in,out] heap Heap que recebe o registro.
 * @param[in] reg Registro a ser inserido.
 * @param[in] args Critérios de comparação.
 * @param[in] n Quantidade de critérios.
 */
void t1_min_heap_insert(t1MinHeap *heap, t1DataReg reg, const argsOrd* args, int n);

/**
 * @brief Extrai o menor registro da Min-Heap do T1.
 *
 * @param[in,out] heap Heap da qual será extraído o registro.
 * @param[in] args Critérios de comparação.
 * @param[in] n Quantidade de critérios.
 */
t1DataReg t1_min_heap_extract(t1MinHeap *heap, const argsOrd* args, int n);

/**
 * @brief Compara dois registros do T1 pelos critérios informados.
 *
 * @param[in] a Primeiro registro.
 * @param[in] b Segundo registro.
 * @param[in] args Critérios de ordenação.
 * @param[in] n Quantidade de critérios.
 */
int t1Ord(const t1DataReg *a, const t1DataReg *b, const argsOrd* args, int n);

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
 * @brief Identifica o campo de ordenação do T2.
 *
 * @param[in] nomeCampo Nome do campo a identificar.
 */
int t2_get_search_mode(char* nomeCampo);

/**
 * @brief Cria uma Min-Heap para registros do T2.
 *
 * @param[in] capacity Capacidade inicial da heap.
 */
t2MinHeap* t2_min_heap_create(int capacity);

/**
 * @brief Insere um registro na Min-Heap do T2.
 *
 * @param[in,out] heap Heap que recebe o registro.
 * @param[in] reg Registro a ser inserido.
 * @param[in] args Critérios de comparação.
 * @param[in] n Quantidade de critérios.
 */
void t2_min_heap_insert(t2MinHeap *heap, t2DataReg reg, const argsOrd* args, int n);

/**
 * @brief Extrai o menor registro da Min-Heap do T2.
 *
 * @param[in,out] heap Heap da qual será extraído o registro.
 * @param[in] args Critérios de comparação.
 * @param[in] n Quantidade de critérios.
 */
t2DataReg t2_min_heap_extract(t2MinHeap *heap, const argsOrd* args, int n);

/**
 * @brief Compara dois registros do T2 pelos critérios informados.
 *
 * @param[in] a Primeiro registro.
 * @param[in] b Segundo registro.
 * @param[in] args Critérios de ordenação.
 * @param[in] n Quantidade de critérios.
 */
int t2Ord(const t2DataReg *a, const t2DataReg *b, const argsOrd *args, int n);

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