#include "func.h"
#include "ordenationTools.h"

#include <stdio.h>
#include <stdlib.h>

/* No ZIP recebido, main.c estava vazio. Este despachante atende 15 e 18. */
int main(void)
{
    int op;
    scanf("%d", &op);

    switch(op)
    {
        case(15):
        {
            char arquivoEntrada[100];
            char arquivoSaida[100];
            int tipoArquivo;
            int numCampos;

            scanf("%99s %d %99s %d",
                  arquivoEntrada, &tipoArquivo,
                  arquivoSaida, &numCampos);

            argsOrd* args = determineArgsOrd(numCampos);

            func15(arquivoEntrada, tipoArquivo, arquivoSaida, args, numCampos);

            free(args);

            break;
        }
        case(16):
        {
            char arquivoEntrada1[100];
            char arquivoEntrada2[100];
            char nomeCampo1[100];
            char nomeCampo2[100];

            scanf("%99s %99s %99s %99s", arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2);

            func16(arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2);

            break;
        }
        case(17):
        {
            char arquivoEntrada1[100];
            char arquivoEntrada2[100];
            char nomeCampo1[100];
            char nomeCampo2[100];

            scanf("%99s %99s %99s %99s", arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2);

            func17(arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2);

            break;
        }
        case(18):
        {
            char arquivoEntrada1[100];
            char arquivoEntrada2[100];
            char nomeCampo1[100];
            char nomeCampo2[100];

            scanf("%99s %99s %99s %99s", arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2);

            func18(arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2);

            break;
        }
        case(19):
        {
            char arquivoEntrada1[100];
            char arquivoEntrada2[100];
            char nomeCampo1[100];
            char nomeCampo2[100];
            int n;

            scanf("%99s %99s %99s %99s %d", arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2, &n);

            func19(arquivoEntrada1, nomeCampo1, arquivoEntrada2, nomeCampo2, n);

            break;
        }
        case(20):
        {
            char arquivoEntrada1[100];
            char arquivoEntrada2[100];
            char nomeCampo1[100];
            char nomeCampo2[100];
            int n;

            if(scanf("%99s %99s %99s %99s %d",
                    arquivoEntrada1, nomeCampo1,
                    arquivoEntrada2, nomeCampo2, &n) != 5)
            {
                printf("Falha na execução da funcionalidade.\n");
                break;
            }

            func20(arquivoEntrada1, nomeCampo1,
                arquivoEntrada2, nomeCampo2, n);

            break;
        }
    }
}
