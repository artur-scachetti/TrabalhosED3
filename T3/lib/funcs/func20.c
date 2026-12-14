#include "func.h"
#include "graphTools.h"

#include <stdio.h>
#include <string.h>

void func20(char* arquivoEntrada1, char* nomeCampo1, char* arquivoEntrada2, char* nomeCampo2, int n)
{
    Graph* graph = NULL;

    if(strcmp(nomeCampo1, "idPoPs") != 0 ||
       strcmp(nomeCampo2, "idPoPs") != 0 ||
       n < 0 ||
       !graph_build(arquivoEntrada1, arquivoEntrada2, &graph))
    {
        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    //O grafo se mantém o mesmo em cada verificação.
    for(int i = 0; i < n; i++)
    {
        int m, origem, destino, parada;
        long long distancia;

        if(scanf("%d %d %d %d", &m, &origem, &destino, &parada) != 4 ||
           !graph_shortest_path(graph, origem, destino, parada, &distancia))
        {
            printf("Falha na execução da funcionalidade.\n");
            break;
        }

        if(distancia == -1)
            printf("Comprimento do caminho entre %d e %d parando em %d: -1\n",
                   origem, destino, parada);
        else
            printf("Comprimento do caminho entre %d e %d parando em %d: %lld Mbps\n",
                   origem, destino, parada, distancia);
    }

    graph_free(graph);
}