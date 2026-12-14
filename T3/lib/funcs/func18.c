#include "func.h"
#include "graphTools.h"

#include <stdio.h>
#include <string.h>

void func18(char *arquivoEntrada1, char *nomeCampo1, char *arquivoEntrada2, char *nomeCampo2)
{
    Graph *graph = NULL;
    unsigned long long total = 0;

    //Verifica os parâmetros e constrói o grafo.
    if (strcmp(nomeCampo1, "idPoPs") != 0 || strcmp(nomeCampo2, "idPoPs") != 0 || !graph_build(arquivoEntrada1, arquivoEntrada2, &graph)) 
    {
        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    //Calcula a quantidade de ciclos simples.
    if (!graph_count_simple_cycles(graph, &total)) 
    {
        printf("Falha na execução da funcionalidade.\n");
    } 
    else 
    {
        printf("Quantidade de ciclos: %llu\n", total);
    }

    graph_free(graph);
}
