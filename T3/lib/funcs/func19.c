#include "func.h"
#include "graphTools.h"

#include <stdio.h>
#include <string.h>

void func19(char* arquivoEntrada1, char* nomeCampo1, char* arquivoEntrada2, char* nomeCampo2, int n)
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

    //O grafo se mantém o mesmo em toda consulta.
    for(int i = 0; i < n; i++)
    {
        int m, origem, destino;
        long long fluxo;

        if(scanf("%d %d %d", &m, &origem, &destino) != 3 ||
           !graph_max_flow(graph, origem, destino, &fluxo))
        {
            printf("Falha na execução da funcionalidade.\n");
            break;
        }

        if(fluxo < 0)
            printf("Fluxo máximo entre %d e %d: -1\n",
                   origem, destino);
        else
            printf("Fluxo máximo entre %d e %d: %lld Mbps\n",
                   origem, destino, fluxo);
    }

    graph_free(graph);
}