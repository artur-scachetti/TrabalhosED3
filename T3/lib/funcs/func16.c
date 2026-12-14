#include "func.h"
#include "t1Tools.h"
#include "t2Tools.h"
#include "joinTools.h"

#include <stdio.h>
#include <string.h>

void func16(const char *arqEntrada1, const char *nomeCampo1, const char *arqEntrada2, const char *nomeCampo2) {

    if (arqEntrada1 == NULL || arqEntrada2 == NULL ||
        nomeCampo1 == NULL || nomeCampo2 == NULL ||
        strcmp(nomeCampo1, "idPoPs") != 0 ||
        strcmp(nomeCampo2, "idPoPs") != 0) {

        printf("Falha no processamento do arquivo.\n");
        return;
    }

    FILE *fPoPs = NULL;
    t2HeaderReg headerT2;

    //Abre os dois arquivos e realiza a junção.
    if (!t2_read_func_init((char *)arqEntrada1, &fPoPs, &headerT2)) {

        printf("Falha no processamento do arquivo.\n");
        return;
    }

    FILE *fConectaPops = NULL;
    t1HeaderReg headerT1;
    if (!t1_read_func_init((char *)arqEntrada2, &fConectaPops, &headerT1)) {

        fclose(fPoPs);
        printf("Falha no processamento do arquivo.\n");
        return;
    }

    int foundMatch = cosequentialJoin(fPoPs, fConectaPops);

    fclose(fPoPs);
    fclose(fConectaPops);

    if (!foundMatch) {
        printf("Registro inexistente.\n");
    }
}