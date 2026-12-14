#include "../../include/generalTools.h"
#include "../../include/ordenationTools.h"
#include "../../include/t1Tools.h"
#include "../../include/t2Tools.h"
#include "../../include/fornecidas.h"

void func15(char* arqEntrada, int tipoArquivo, char* arqSaida, argsOrd* args, int n) 
{
     if (args == NULL || n <= 0) {
        
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    int sucess = 0;

    if (tipoArquivo == 1) {
        sucess = t1FileOrd(arqEntrada, arqSaida, args, n);

    } else if (tipoArquivo == 2) {
        sucess = t2FileOrd(arqEntrada, arqSaida, args, n);
    }

    if (!sucess) {

        printf("Falha no processamento do arquivo.\n");
        return;
    }

    BinarioNaTela(arqSaida);
}
