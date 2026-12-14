#ifndef GRAPH_TOOLS_H
#define GRAPH_TOOLS_H

#include <stddef.h>

/* Vizinho de um vértice, em lista de adjacência ordenada por idPoPs. */
typedef struct GraphEdge {
    size_t destination;           /* Índice no vetor de vértices. */
    double velocityGbps;
    struct GraphEdge *next;
} GraphEdge;

/* Dados de um PoP e sua lista de arestas. */
typedef struct {
    int idPoPs;
    char *nomePops;
    char *nomePais;
    char siglaPais[2];
    GraphEdge *adj;
} GraphVertex;

typedef struct {
    size_t size;
    GraphVertex *vertices;    
} Graph;

/**
 * @brief Constrói um grafo não direcionado com listas de adjacência.
 *
 * @param[in] popsFile Arquivo binário de PoPs.
 * @param[in] connectionsFile Arquivo binário de conexões.
 * @param[out] result Ponteiro que recebe o grafo criado.
 */
int graph_build(const char *popsFile, const char *connectionsFile, Graph **result);

/**
 * @brief Conta os ciclos simples existentes no grafo.
 *
 * @param[in] graph Grafo a ser percorrido.
 * @param[out] result Quantidade de ciclos encontrados.
 */
int graph_count_simple_cycles(const Graph *graph, unsigned long long *result);

/**
 * @brief Libera a memória alocada para o grafo.
 *
 * @param[in] graph Grafo que será liberado.
 */
void graph_free(Graph *graph);

/**
 * @brief Busca um caminho aumentante por BFS.
 *
 * @param[in] residual Matriz de capacidades residuais.
 * @param[in] n Quantidade de vértices.
 * @param[in] origem Índice do vértice de origem.
 * @param[in] destino Índice do vértice de destino.
 * @param[out] pai Vetor com os predecessores do caminho.
 * @param[out] fila Vetor auxiliar usado na busca.
 */
int buscaCaminho(long long* residual, size_t n, size_t origem, size_t destino, size_t* pai, size_t* fila);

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
