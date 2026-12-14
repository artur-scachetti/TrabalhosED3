#include "joinTools.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int t1_read_next_valid(t1DataReg *reg, FILE *fEntrada) {
    //Avança no arquivo até encontrar um registro não removido.
    while (t1_data_read(reg, fEntrada) != 0) {

        if (reg->removido == '0')
            return 1;
    }
    return 0;
}

static int t2_read_next_valid(t2DataReg *reg, FILE *fEntrada) {
    //Avança no arquivo até encontrar um registro não removido.
    while (t2_data_read(reg, fEntrada) != 0) {

        if (reg->removido == '0')
            return 1;

        t2_free_data_reg(reg);
    }
    return 0;
}

static void print_t1_join_fields(const t1DataReg *reg) {
    
    if (reg->idPoPsConectado == -1)
        printf(" NULO");
    else
        printf(" %d", reg->idPoPsConectado);

   
    if (reg->velocidade == -1)
        printf(" NULO");
    else
        printf(" %d", reg->velocidade);

    
    if (reg->unidadeMedida == '$')
        printf(" NULO");
    else
        printf(" %c", reg->unidadeMedida);
}

static void print_t2_join_fields(const t2DataReg *reg) {
    
    if (reg->idPoPs == -1)
        printf("NULO");
    else
        printf("%d", reg->idPoPs);

    
    if (reg->nomePops == NULL || reg->nomePops[0] == '\0')
        printf(" NULO");
    else
        printf(" %s", reg->nomePops);

    
    if (reg->nomePais == NULL || reg->nomePais[0] == '\0')
        printf(" NULO");
    else
        printf(" %s", reg->nomePais);

    
    if (strncmp(reg->siglaPais, "$$", 2) == 0)
        printf(" NULO");
    else
        printf(" %.2s", reg->siglaPais);
}

int cosequentialJoin(FILE *fPoPs, FILE *fPopsConecta) {

    t2DataReg regT2;            
    t1DataReg regT1;      
          
    int hasT2 = 0;              
    int hasT1 = 0;              
    int foundMatch = 0;         

    hasT2 = t2_read_next_valid(&regT2, fPoPs);
    hasT1 = t1_read_next_valid(&regT1, fPopsConecta);

    while (hasT2 && hasT1) {

        if (regT2.idPoPs == -1 || regT1.idPoPs == -1)
            break;

        //Avança no arquivo cujo idPoPs é menor.
        if (regT2.idPoPs < regT1.idPoPs) {

            t2_free_data_reg(&regT2);
            hasT2 = t2_read_next_valid(&regT2, fPoPs);

        } else if (regT2.idPoPs > regT1.idPoPs) {

            hasT1 = t1_read_next_valid(&regT1, fPopsConecta);

        } 
        //Quando os identificadores coincidem, imprime os registros.
        else {

            foundMatch = 1;
            print_t2_join_fields(&regT2);

            while (hasT1 && regT1.idPoPs == regT2.idPoPs) {

                print_t1_join_fields(&regT1);
                hasT1 = t1_read_next_valid(&regT1, fPopsConecta);
            }
            putchar('\n');

            t2_free_data_reg(&regT2);
            hasT2 = t2_read_next_valid(&regT2, fPoPs);
        }
    }

    if (hasT2)
        t2_free_data_reg(&regT2);

    return foundMatch;
}