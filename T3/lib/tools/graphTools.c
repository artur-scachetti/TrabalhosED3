#include "graphTools.h"
#include "t1Tools.h"
#include "t2Tools.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//Busca binária pelo idPoPs.
static int find_vertex(const Graph *graph, int idPoPs, size_t *index)
{
    size_t esquerda = 0;
    size_t direita = graph->tam;

    while(esquerda < direita)
    {
        size_t meio = esquerda + (direita - esquerda) / 2;

        if(graph->vertices[meio].idPoPs == idPoPs)
        {
            *index = meio;
            return 1;
        }

        if(graph->vertices[meio].idPoPs < idPoPs)
            esquerda = meio + 1;
        else
            direita = meio;
    }

    return 0;
}

static int insert_adj(GraphVertex *vertex, size_t dest, double velGbps)
{
    GraphEdge **pos = &vertex->adj;

    //Encontra a posição correta, de forma que mantenha a lista de adjacências ordenada
    while (*pos != NULL && (*pos)->destino < dest)
        pos = &(*pos)->prox;

    //Evita inserir conexões repetidas
    if (*pos != NULL && (*pos)->destino == dest)
        return 1;

    GraphEdge *aresta = malloc(sizeof(*aresta));
    if (aresta == NULL)
        return 0;

    aresta->destino = dest;
    aresta->velGbps = velGbps;
    aresta->prox = *pos;
    *pos = aresta;
    return 1;
}

void graph_free(Graph *graph)
{
    if (graph == NULL)
        return;

    for (size_t i = 0; i < graph->tam; i++) 
    {
        GraphEdge *aresta = graph->vertices[i].adj;
        while (aresta != NULL) 
        {
            GraphEdge *prox = aresta->prox;
            free(aresta);
            aresta = prox;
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
        //Aloca o vetor de vértices.
        graph->vertices = calloc(capacidade ? capacidade : 1, sizeof(*graph->vertices));
        sucesso = graph->vertices != NULL;
    }

    if(sucesso)
    {
        t2DataReg data;

        //Lê os dados e os armazena no vetor de vértices.
        while(sucesso && t2_data_read(&data, pops))
        {
            if(data.removido != '0')
            {
                t2_free_data_reg(&data);
                continue;
            }

            if(graph->tam == capacidade ||
               (graph->tam > 0 && data.idPoPs <= graph->vertices[graph->tam - 1].idPoPs))
            {
                t2_free_data_reg(&data);
                sucesso = 0;
                break;
            }

            GraphVertex *vertice = &graph->vertices[graph->tam++];

            vertice->idPoPs = data.idPoPs;
            vertice->nomePops = data.nomePops;
            vertice->nomePais = data.nomePais;

            memcpy(vertice->siglaPais, data.siglaPais, 2);
        }
    }

    if(sucesso)
    {
        t1DataReg data;

        //Insere as arestas nas listas dos vértices.
        while(sucesso && t1_data_read(&data, connections))
        {
            size_t indiceOrigem, indiceDestino;

            if(data.removido != '0' ||
               !find_vertex(graph, data.idPoPs, &indiceOrigem) ||
               !find_vertex(graph, data.idPoPsConectado, &indiceDestino) || indiceOrigem == indiceDestino)
                continue;

            double velocidade;

            //Converte para a unidade correta
            if(data.unidadeMedida == 'M')
                velocidade = data.velocidade / 1024.0;
            else
                velocidade = data.velocidade;

            sucesso = insert_adj(&graph->vertices[indiceOrigem], indiceDestino, velocidade) &&
                      insert_adj(&graph->vertices[indiceDestino], indiceOrigem, velocidade);
        }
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

typedef struct {
    const Graph *graph;
    unsigned char *visitado;
    unsigned long long contagem;
} CycleCount;


static void count_dfs(CycleCount *estado, size_t origem, size_t atual,
                      size_t primeiro, size_t tamanho)
{
    for(const GraphEdge *edge = estado->graph->vertices[atual].adj;
        edge != NULL; edge = edge->prox)
    {
        size_t prox = edge->destino;

        //Conta o ciclo quando retorna à origem.
        if(prox == origem && tamanho >= 3 && primeiro < atual)
            estado->contagem++;

        //Visita apenas vértices não utilizados e maiores que a origem.
        else if(prox > origem && !estado->visitado[prox])
        {
            estado->visitado[prox] = 1;

            count_dfs(estado, origem, prox, primeiro, tamanho + 1);

            estado->visitado[prox] = 0;
        }
    }
}

int graph_count_simple_cycles(const Graph *graph, unsigned long long *total)
{
    if(graph == NULL || total == NULL)
        return 0;

    *total = 0;

    if(graph->tam == 0)
        return 1;

    CycleCount estado = {graph, calloc(graph->tam, sizeof(unsigned char)), 0};

    if(estado.visitado == NULL)
        return 0;

    //Realiza busca em profundidade para cada possível vértice de origem.
    for(size_t origem = 0; origem < graph->tam; origem++)
    {
        estado.visitado[origem] = 1;

        for(const GraphEdge *edge = graph->vertices[origem].adj;
            edge != NULL; edge = edge->prox)
        {
            size_t primeiro = edge->destino;

            //Considera apenas ciclos cuja origem possui o menor índice.
            if(primeiro <= origem)
                continue;

            estado.visitado[primeiro] = 1;

            count_dfs(&estado, origem, primeiro, primeiro, 2);

            estado.visitado[primeiro] = 0;
        }

        estado.visitado[origem] = 0;
    }

    *total = estado.contagem;

    free(estado.visitado);

    return 1;
}

static int buscaCaminho(long long* residual, size_t numVertices, size_t origem, size_t destino, size_t* pai, size_t* fila)
{
    for(size_t i = 0; i < numVertices; i++)
        pai[i] = numVertices;

    size_t inicio = 0;
    size_t fim = 0;

    pai[origem] = origem;
    fila[fim++] = origem;

    while(inicio < fim)
    {
        size_t verticeAtual = fila[inicio++];
        size_t verticeVizinho;

        for(verticeVizinho = 0; verticeVizinho < numVertices; verticeVizinho++)
        {
            if(pai[verticeVizinho] == numVertices && residual[verticeAtual * numVertices + verticeVizinho] > 0)
            {
                pai[verticeVizinho] = verticeAtual;

                if(verticeVizinho == destino)
                    return 1;

                fila[fim++] = verticeVizinho;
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

    if(!find_vertex(graph, idOrigem, &origem) || !find_vertex(graph, idDestino, &destino) || origem == destino)
        return 1;

    size_t numVertices = graph->tam;

    size_t total = numVertices * numVertices;

    if(total / numVertices != numVertices)
        return 0;

    size_t bytes = total * sizeof(long long);

    if(total != 0 && bytes / sizeof(long long) != total)
        return 0;

    //Cria a matriz para controlar as capacidades disponíveis.    
    long long* residual = calloc(numVertices * numVertices, sizeof(long long));
    size_t* pai = malloc(numVertices * sizeof(size_t));
    size_t* fila = malloc(numVertices * sizeof(size_t));

    if(residual == NULL || pai == NULL || fila == NULL)
    {
        free(residual);
        free(pai);
        free(fila);
        return 0;
    }

    size_t indiceOrigem;
    //Converte as velocidades para Mbps e inicializa as capacidades.
    for(indiceOrigem = 0; indiceOrigem < numVertices; indiceOrigem++)
    {
        for(const GraphEdge* aresta = graph->vertices[indiceOrigem].adj;
            aresta != NULL; aresta = aresta->prox)
        {
            long long capacidade =
                (long long)(aresta->velGbps * 1024.0);

            if(capacidade > 0)
                residual[indiceOrigem * numVertices + aresta->destino] = capacidade;
        }
    }

    long long fluxoTotal = 0;
    int sucesso = 1;

    //Procura caminhos enquanto existir capacidade disponível.
    while(buscaCaminho(residual, numVertices, origem, destino, pai, fila))
    {
        long long aumento = -1;
        size_t atual;

        //Determina a menor capacidade do caminho encontrado.
        for(atual = destino; atual != origem; atual = pai[atual])
        {
            size_t anterior = pai[atual];

            if(aumento == -1 || residual[anterior * numVertices + atual] < aumento)
                aumento = residual[anterior * numVertices + atual];
        }
        //Atualiza as capacidades nos dois sentidos do caminho.
        for(atual = destino; atual != origem; atual = pai[atual])
        {
            size_t anterior = pai[atual];

            residual[anterior * numVertices + atual] -= aumento;
            residual[atual * numVertices + anterior] += aumento;
        }

        fluxoTotal += aumento;
    }

    free(residual);
    free(pai);
    free(fila);

    if(sucesso)
    {
        if(fluxoTotal > 0)
            *resultado = fluxoTotal;
        else
            *resultado = -1;
    }

    return sucesso;
}

static int dijkstra(Graph* graph, size_t origem, long long* distancias)
{
    size_t numVertices = graph->tam;

    unsigned char* visitado = calloc(numVertices, sizeof(unsigned char));

    if(visitado == NULL)
        return 0;

    for(size_t i = 0; i < numVertices; i++)
        distancias[i] = -1;

    distancias[origem] = 0;

    int sucesso = 1;

    for(size_t k = 0; k < numVertices && sucesso; k++)
    {
        size_t verticeAtual = numVertices;

        for(size_t i = 0; i < numVertices; i++)
        {
            if(!visitado[i] && distancias[i] >= 0 &&
               (verticeAtual == numVertices || distancias[i] < distancias[verticeAtual]))
                verticeAtual = i;
        }

        if(verticeAtual == numVertices)
            break;

        visitado[verticeAtual] = 1;

        for(const GraphEdge* aresta = graph->vertices[verticeAtual].adj;
            aresta != NULL; aresta = aresta->prox)
        {
            size_t verticeVizinho = aresta->destino;

            double velocidade = aresta->velGbps * 1024.0;

            if(verticeVizinho >= numVertices || velocidade < 0)
            {
                sucesso = 0;
                break;
            }

            long long peso = (long long)velocidade;

            if(!visitado[verticeVizinho])
            {
                long long nova = distancias[verticeAtual] + peso;

                if(distancias[verticeVizinho] == -1 || nova < distancias[verticeVizinho])
                    distancias[verticeVizinho] = nova;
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

    long long* distancias = malloc(graph->tam * sizeof(long long));

    if(distancias == NULL)
        return 0;

    //Calcula as menores distâncias partindo da parada obrigatória.
    int sucesso = dijkstra(graph, parada, distancias);

    //Soma os caminhos da parada até a origem e até o destino.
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

static void print_speed_mbps(double velGbps)
{
    if (velGbps < 0.0) {
        printf(" NULO");
        return;
    }

    double mbps = velGbps * 1024.0;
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

    for (size_t i = 0; i < graph->tam; i++) {
        const GraphVertex *v = &graph->vertices[i];

        if (v->adj == NULL)
            continue;

        print_vertex_fields(v);

        for (const GraphEdge *aresta = v->adj; aresta != NULL; aresta = aresta->prox) {
            int idDest = graph->vertices[aresta->destino].idPoPs;

            if (idDest == -1)
                printf(" NULO");
            else
                printf(" %d", idDest);

            print_speed_mbps(aresta->velGbps);
        }

        putchar('\n');
    }
}