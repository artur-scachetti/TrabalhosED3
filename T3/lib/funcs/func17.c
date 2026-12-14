#include "graphTools.h"

#include <stdio.h>
#include <string.h>

void func17(const char *arqEntrada1, const char *nomeCampo1, const char *arqEntrada2, const char *nomeCampo2) {

    if (arqEntrada1 == NULL || arqEntrada2 == NULL ||
        nomeCampo1 == NULL || nomeCampo2 == NULL ||
        strcmp(nomeCampo1, "idPoPs") != 0 ||
        strcmp(nomeCampo2, "idPoPs") != 0) {

        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    //Constrói o grafo e imprime suas listas de adjacência.
    Graph *graph = NULL;
    if (!graph_build(arqEntrada1, arqEntrada2, &graph)) {

        printf("Falha na execução da funcionalidade.\n");
        return;
    }

    graph_print(graph);

    graph_free(graph);
}