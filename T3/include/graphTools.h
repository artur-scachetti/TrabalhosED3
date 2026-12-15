/**
 * @file graphTools.h
 * @brief Funções usadas para criar e operar os grafos.
 */
#ifndef GRAPH_TOOLS_H
#define GRAPH_TOOLS_H

#include <stddef.h>

typedef struct GraphEdge {
    size_t destino;           
    double velGbps;
    struct GraphEdge *prox;
} GraphEdge;

typedef struct {
    int idPoPs;
    char *nomePops;
    char *nomePais;
    char siglaPais[2];
    GraphEdge *adj;
} GraphVertex;

typedef struct {
    size_t tam;
    GraphVertex *vertices;    
} Graph;

/**
 * @brief Constrói um grafo não direcionado com listas de adjacência.
 *
 * @param[in] popsFile Arquivo binário de PoPs.
 * @param[in] connectionsFile Arquivo binário de conexões.
 * @param[out] result Ponteiro que recebe o grafo criado.
 */
int graph_build(const char *popsFile, const char *connectionsFile, Graph **resultado);

/**
 * @brief Conta os ciclos simples existentes no grafo.
 *
 * @param[in] graph Grafo a ser percorrido.
 * @param[out] result Quantidade de ciclos encontrados.
 */
int graph_count_simple_cycles(const Graph *graph, unsigned long long *resultado);

/**
 * @brief Libera a memória alocada para o grafo.
 *
 * @param[in] graph Grafo que será liberado.
 */
void graph_free(Graph *graph);

/**
 * @brief Calcula o fluxo máximo entre dois PoPs.
 *
 * @param[in] graph Grafo utilizado no cálculo.
 * @param[in] idOrigem Identificador do PoP de origem.
 * @param[in] idDestino Identificador do PoP de destino.
 * @param[out] resultado Fluxo máximo calculado em Mbps.
 */
int graph_max_flow(Graph* graph, int idOrigem,int idDestino, long long* resultado);

/**
 * @brief Calcula o caminho mínimo com parada obrigatória.
 *
 * @param[in] graph Grafo utilizado no cálculo.
 * @param[in] idOrigem Identificador do PoP de origem.
 * @param[in] idDestino Identificador do PoP de destino.
 * @param[in] idParada Identificador da parada obrigatória.
 * @param[out] resultado Comprimento do caminho em Mbps.
 */
int graph_shortest_path(Graph* graph, int idOrigem, int idDestino, int idParada, long long* resultado);

/**
 * @brief Printa os vértices de um grafo
 * 
 * @param[in] graph Grafo a ser printado.
 */
void graph_print(const Graph *graph);

#endif
