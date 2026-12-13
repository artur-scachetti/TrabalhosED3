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

int intCmp(int a, int b);

int charCmp(const char a, const char b);

int strCmp(const char* a, const char* b);

int abbCmp(const char a[2], const char b[2]);

argsOrd* determineArgsOrd(int n);

int t1_get_search_mode(char* nomeCampo);

t1MinHeap* t1_min_heap_create(int capacity);

void t1_min_heap_insert(t1MinHeap *heap, t1DataReg reg, const argsOrd* args, int n);

t1DataReg t1_min_heap_extract(t1MinHeap *heap, const argsOrd* args, int n);

int t1Ord(const t1DataReg *a, const t1DataReg *b, const argsOrd* args, int n);

int t1FileOrd(const char* arqEntrada, const char* arqSaida, argsOrd *args, int n);

int t2_get_search_mode(char* nomeCampo);

t2MinHeap* t2_min_heap_create(int capacity);

void t2_min_heap_insert(t2MinHeap *heap, t2DataReg reg, const argsOrd* args, int n);

t2DataReg t2_min_heap_extract(t2MinHeap *heap, const argsOrd* args, int n);

int t2Ord(const t2DataReg *a, const t2DataReg *b, const argsOrd *args, int n);

int t2FileOrd(const char *arqEntrada, const char *arqSaida, argsOrd* args, int n);

#endif