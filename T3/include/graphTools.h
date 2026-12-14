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
    GraphVertex *vertices;        /* Ordenados por idPoPs. */
} Graph;

/* Lê arquivos consistentes e constrói grafo não direcionado em memória. */
int graph_build(const char *popsFile, const char *connectionsFile, Graph **result);

void graph_print(const Graph *graph);

/* Conta cada ciclo simples exatamente uma vez (sem orientação). */
int graph_count_simple_cycles(const Graph *graph, unsigned long long *result);

void graph_free(Graph *graph);

int buscaCaminho(long long* residual, size_t n, size_t origem, size_t destino, size_t* pai, size_t* fila);

int graph_max_flow(Graph* graph, int idOrigem,int idDestino, long long* resultado);

#endif
