#include "graphTools.h"
#include "t1Tools.h"
#include "t2Tools.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static int find_vertex(const Graph *graph, int idPoPs, size_t *index)
{
    size_t left = 0;
    size_t right = graph->size;

    while(left < right)
    {
        size_t mid = left + (right - left) / 2;

        if(graph->vertices[mid].idPoPs == idPoPs)
        {
            *index = mid;
            return 1;
        }

        if(graph->vertices[mid].idPoPs < idPoPs)
            left = mid + 1;
        else
            right = mid;
    }

    return 0;
}

static int insert_adj(GraphVertex *vertex, size_t dest, double speedGbps)
{
    GraphEdge **pos = &vertex->adj;

    while (*pos != NULL && (*pos)->destination < dest)
        pos = &(*pos)->next;

    if (*pos != NULL && (*pos)->destination == dest)
        return 1;

    GraphEdge *edge = malloc(sizeof(*edge));
    if (edge == NULL)
        return 0;

    edge->destination = dest;
    edge->velocityGbps = speedGbps;
    edge->next = *pos;
    *pos = edge;
    return 1;
}

void graph_free(Graph *graph)
{
    if (graph == NULL)
        return;

    for (size_t i = 0; i < graph->size; i++) {
        GraphEdge *edge = graph->vertices[i].adj;
        while (edge != NULL) {
            GraphEdge *next = edge->next;
            free(edge);
            edge = next;
        }
        free(graph->vertices[i].nomePops);
        free(graph->vertices[i].nomePais);
    }
    free(graph->vertices);
    free(graph);
}

int graph_build(const char *arquivoEntrada1, const char *arquivoEntrada2, Graph **result)
{
    if(result == NULL)
        return 0;

    *result = NULL;

    FILE *pops = NULL;
    FILE *connections = NULL;
    t2HeaderReg popsHeader;
    t1HeaderReg connectionsHeader;

    if(!t2_read_func_init((char *)arquivoEntrada1, &pops, &popsHeader))
        return 0;

    if(!t1_read_func_init((char *)arquivoEntrada2, &connections, &connectionsHeader))
    {
        fclose(pops);
        return 0;
    }

    Graph *graph = calloc(1, sizeof(*graph));
    int sucesso = graph != NULL && popsHeader.nroPoPs >= 0;
    size_t capacidade = sucesso ? (size_t)popsHeader.nroPoPs : 0;

    if(sucesso)
    {
        graph->vertices = calloc(capacidade ? capacidade : 1, sizeof(*graph->vertices));
        sucesso = graph->vertices != NULL;
    }

    if(sucesso)
    {
        t2DataReg data;

        while(sucesso && t2_data_read(&data, pops))
        {
            if(data.removido != '0')
            {
                t2_free_data_reg(&data);
                continue;
            }

            if(graph->size == capacidade ||
               (graph->size > 0 && data.idPoPs <= graph->vertices[graph->size - 1].idPoPs))
            {
                t2_free_data_reg(&data);
                sucesso = 0;
                break;
            }

            GraphVertex *vertice = &graph->vertices[graph->size++];

            vertice->idPoPs = data.idPoPs;
            vertice->nomePops = data.nomePops;
            vertice->nomePais = data.nomePais;

            memcpy(vertice->siglaPais, data.siglaPais, 2);
        }

        if(ferror(pops) || graph->size != capacidade)
            sucesso = 0;
    }

    if(sucesso)
    {
        t1DataReg data;

        while(sucesso && t1_data_read(&data, connections))
        {
            size_t u, v;

            if(data.removido != '0' ||
               !find_vertex(graph, data.idPoPs, &u) ||
               !find_vertex(graph, data.idPoPsConectado, &v) || u == v)
                continue;

            double velocidade = data.unidadeMedida == 'M'
                              ? data.velocidade / 1024.0 : data.velocidade;

            sucesso = insert_adj(&graph->vertices[u], v, velocidade) &&
                      insert_adj(&graph->vertices[v], u, velocidade);
        }

        if(ferror(connections))
            sucesso = 0;
    }

    fclose(pops);
    fclose(connections);

    if(!sucesso)
    {
        graph_free(graph);
        return 0;
    }

    *result = graph;
    return 1;
}

static void print_vertex_fields(const GraphVertex *v)
{
    if (v->idPoPs == -1)
        printf("NULO");
    else
        printf("%d", v->idPoPs);

    if (v->nomePops == NULL || v->nomePops[0] == '\0')
        printf(" NULO");
    else
        printf(" %s", v->nomePops);

    if (v->nomePais == NULL || v->nomePais[0] == '\0')
        printf(" NULO");
    else
        printf(" %s", v->nomePais);

    if (strncmp(v->siglaPais, "$$", 2) == 0)
        printf(" NULO");
    else
        printf(" %.2s", v->siglaPais);
}

static void print_speed_mbps(double velocityGbps)
{
    if (velocityGbps < 0.0) {
        printf(" NULO");
        return;
    }

    double mbps = velocityGbps * 1024.0;
    long long inteiro = (long long)(mbps + 0.5);
    double diff = mbps - (double)inteiro;

    if (diff < 0.0)
        diff = -diff;

    if (diff < 1e-6)
        printf(" %lld Mbps", inteiro);
    else
        printf(" %.2f Mbps", mbps);
}

void graph_print(const Graph *graph)
{
    if (graph == NULL)
        return;

    for (size_t i = 0; i < graph->size; i++) {
        const GraphVertex *v = &graph->vertices[i];

        if (v->adj == NULL)
            continue;

        print_vertex_fields(v);

        for (const GraphEdge *e = v->adj; e != NULL; e = e->next) {
            int idDest = graph->vertices[e->destination].idPoPs;

            if (idDest == -1)
                printf(" NULO");
            else
                printf(" %d", idDest);

            print_speed_mbps(e->velocityGbps);
        }

        putchar('\n');
    }
}

typedef struct {
    const Graph *graph;
    unsigned char *visited;
    unsigned long long count;
} CycleCount;


static void count_dfs(CycleCount *state, size_t origin, size_t current,
                      size_t first, size_t length)
{
    for(const GraphEdge *edge = state->graph->vertices[current].adj;
        edge != NULL; edge = edge->next)
    {
        size_t next = edge->destination;

        if(next == origin && length >= 3 && first < current)
            state->count++;

        else if(next > origin && !state->visited[next])
        {
            state->visited[next] = 1;

            count_dfs(state, origin, next, first, length + 1);

            state->visited[next] = 0;
        }
    }
}

int graph_count_simple_cycles(const Graph *graph, unsigned long long *result)
{
    if(graph == NULL || result == NULL)
        return 0;

    *result = 0;

    if(graph->size == 0)
        return 1;

    CycleCount state = {graph, calloc(graph->size, sizeof(unsigned char)), 0};

    if(state.visited == NULL)
        return 0;

    for(size_t origin = 0; origin < graph->size; origin++)
    {
        state.visited[origin] = 1;

        for(const GraphEdge *edge = graph->vertices[origin].adj;
            edge != NULL; edge = edge->next)
        {
            size_t first = edge->destination;

            if(first <= origin)
                continue;

            state.visited[first] = 1;

            count_dfs(&state, origin, first, first, 2);

            state.visited[first] = 0;
        }

        state.visited[origin] = 0;
    }

    *result = state.count;

    free(state.visited);

    return 1;
}

int buscaCaminho(long long* residual, size_t n, size_t origem, size_t destino, size_t* pai, size_t* fila)
{
    for(size_t i = 0; i < n; i++)
        pai[i] = n;

    size_t inicio = 0;
    size_t fim = 0;

    pai[origem] = origem;
    fila[fim++] = origem;

    while(inicio < fim)
    {
        size_t u = fila[inicio++];

        for(size_t v = 0; v < n; v++)
        {
            if(pai[v] == n && residual[u * n + v] > 0)
            {
                pai[v] = u;

                if(v == destino)
                    return 1;

                fila[fim++] = v;
            }
        }
    }

    return 0;
}

int graph_max_flow(Graph* graph, int idOrigem, int idDestino, long long* resultado)
{
    if(graph == NULL || resultado == NULL)
        return 0;

    *resultado = -1;

    size_t origem, destino;

    if(!find_vertex(graph, idOrigem, &origem) ||
       !find_vertex(graph, idDestino, &destino) ||
       origem == destino)
        return 1;

    size_t n = graph->size;

    size_t total = n * n;

    if(total / n != n)
        return 0;

    size_t bytes = total * sizeof(long long);

    if(total != 0 && bytes / sizeof(long long) != total)
        return 0;

    long long* residual = calloc(n * n, sizeof(long long));
    size_t* pai = malloc(n * sizeof(size_t));
    size_t* fila = malloc(n * sizeof(size_t));

    if(residual == NULL || pai == NULL || fila == NULL)
    {
        free(residual);
        free(pai);
        free(fila);
        return 0;
    }

    for(size_t u = 0; u < n; u++)
    {
        for(const GraphEdge* aresta = graph->vertices[u].adj;
            aresta != NULL; aresta = aresta->next)
        {
            long long capacidade =
                (long long)(aresta->velocityGbps * 1024.0);

            if(capacidade > 0)
                residual[u * n + aresta->destination] = capacidade;
        }
    }

    long long fluxoTotal = 0;
    int sucesso = 1;

    while(buscaCaminho(residual, n, origem, destino, pai, fila))
    {
        long long aumento = -1;

        for(size_t v = destino; v != origem; v = pai[v])
        {
            size_t u = pai[v];

            if(aumento == -1 || residual[u * n + v] < aumento)
                aumento = residual[u * n + v];
        }

        for(size_t v = destino; v != origem; v = pai[v])
        {
            size_t u = pai[v];

            residual[u * n + v] -= aumento;
            residual[v * n + u] += aumento;
        }

        fluxoTotal += aumento;
    }

    free(residual);
    free(pai);
    free(fila);

    if(sucesso)
        *resultado = fluxoTotal > 0 ? fluxoTotal : -1;

    return sucesso;
}

static int dijkstra(Graph* graph, size_t origem, long long* distancias)
{
    size_t n = graph->size;

    unsigned char* visitado = calloc(n, sizeof(unsigned char));

    if(visitado == NULL)
        return 0;

    for(size_t i = 0; i < n; i++)
        distancias[i] = -1;

    distancias[origem] = 0;

    int sucesso = 1;

    for(size_t k = 0; k < n && sucesso; k++)
    {
        size_t u = n;

        for(size_t i = 0; i < n; i++)
        {
            if(!visitado[i] && distancias[i] >= 0 &&
               (u == n || distancias[i] < distancias[u]))
                u = i;
        }

        if(u == n)
            break;

        visitado[u] = 1;

        for(const GraphEdge* aresta = graph->vertices[u].adj;
            aresta != NULL; aresta = aresta->next)
        {
            size_t v = aresta->destination;

            double velocidade = aresta->velocityGbps * 1024.0;

            if(v >= n || velocidade < 0)
            {
                sucesso = 0;
                break;
            }

            long long peso = (long long)velocidade;

            if(!visitado[v])
            {
                long long nova = distancias[u] + peso;

                if(distancias[v] == -1 || nova < distancias[v])
                    distancias[v] = nova;
            }
        }
    }

    free(visitado);

    return sucesso;
}

int graph_shortest_path(Graph* graph, int idOrigem, int idDestino, int idParada, long long* resultado)
{
    if(graph == NULL || resultado == NULL)
        return 0;

    *resultado = -1;

    size_t origem, destino, parada;

    if(!find_vertex(graph, idOrigem, &origem) ||
       !find_vertex(graph, idDestino, &destino) ||
       !find_vertex(graph, idParada, &parada))
        return 1;

    long long* distancias = malloc(graph->size * sizeof(long long));

    if(distancias == NULL)
        return 0;

    int sucesso = dijkstra(graph, parada, distancias);

    if(sucesso && distancias[origem] >= 0 && distancias[destino] >= 0)
        *resultado = distancias[origem] + distancias[destino];

    free(distancias);

    return sucesso;
}

static void print_vertex_fields(const GraphVertex *v)
{
    if (v->idPoPs == -1)
        printf("NULO");
    else
        printf("%d", v->idPoPs);

    if (v->nomePops == NULL || v->nomePops[0] == '\0')
        printf(" NULO");
    else
        printf(" %s", v->nomePops);

    if (v->nomePais == NULL || v->nomePais[0] == '\0')
        printf(" NULO");
    else
        printf(" %s", v->nomePais);

    if (strncmp(v->siglaPais, "$$", 2) == 0)
        printf(" NULO");
    else
        printf(" %.2s", v->siglaPais);
}

static void print_speed_mbps(double velocityGbps)
{
    if (velocityGbps < 0.0) {
        printf(" NULO");
        return;
    }

    double mbps = velocityGbps * 1024.0;
    long long inteiro = (long long)(mbps + 0.5);
    double diff = mbps - (double)inteiro;

    if (diff < 0.0)
        diff = -diff;

    if (diff < 1e-6)
        printf(" %lld Mbps", inteiro);
    else
        printf(" %.2f Mbps", mbps);
}

void graph_print(const Graph *graph)
{
    if (graph == NULL)
        return;

    for (size_t i = 0; i < graph->size; i++) {
        const GraphVertex *v = &graph->vertices[i];

        if (v->adj == NULL)
            continue;

        print_vertex_fields(v);

        for (const GraphEdge *e = v->adj; e != NULL; e = e->next) {
            int idDest = graph->vertices[e->destination].idPoPs;

            if (idDest == -1)
                printf(" NULO");
            else
                printf(" %d", idDest);

            print_speed_mbps(e->velocityGbps);
        }

        putchar('\n');
    }
}