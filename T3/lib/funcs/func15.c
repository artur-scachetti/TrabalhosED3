#include "func.h"
#include "ordenationTools.h"
#include "fornecidas.h"

#include <stdio.h>
#include <string.h>

void func15(char* arqEntrada, int tipoArquivo, char* arqSaida, argsOrd* args, int n) 
{
     if (args == NULL || n <= 0) {
        
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    int sucess = 0;

    //Seleciona a ordenação conforme o arquivo de entrada.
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
