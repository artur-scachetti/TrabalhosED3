#include "t1Tools.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

t1HeaderReg t1_header_init()
{
    t1HeaderReg header;

    header.status = '0';
    header.topoPilha = -1;
    header.proxRRN = 0;
    header.nroRegRem = 0;
    header.nroPares = 0;

    return header;
}

void t1_header_write(const t1HeaderReg* header, FILE* arquivoSaida)
{
    fwrite(&header->status, sizeof(char), 1, arquivoSaida);
    fwrite(&header->topoPilha, sizeof(int), 1, arquivoSaida);
    fwrite(&header->proxRRN, sizeof(int), 1, arquivoSaida);
    fwrite(&header->nroRegRem, sizeof(int), 1, arquivoSaida);
    fwrite(&header->nroPares, sizeof(int), 1, arquivoSaida);
}

int t1_header_read(t1HeaderReg* header, FILE* arquivoEntrada)
{
    if (fread(&header->status, sizeof(char), 1, arquivoEntrada) != 1 ||
        fread(&header->topoPilha, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->proxRRN, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroRegRem, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroPares, sizeof(int), 1, arquivoEntrada) != 1)
        return 0;
        
    return header->status == '1';
}

int t1_read_func_init(char* arquivo, FILE** f, t1HeaderReg* header)
{
    *f = fopen(arquivo, "rb");
    if (*f == NULL)
        return 0;

    if (!t1_header_read(header, *f)) {
        fclose(*f);
        *f = NULL;
        return 0;
    }
    return 1;
}

void t1_data_write(const t1DataReg* data, FILE* arquivoSaida)
{
    fwrite(&data->removido, sizeof(char), 1, arquivoSaida);
    fwrite(&data->encadeamentoPilha, sizeof(int), 1, arquivoSaida);
    fwrite(&data->idPoPs, sizeof(int), 1, arquivoSaida);
    fwrite(&data->idPoPsConectado, sizeof(int), 1, arquivoSaida);
    fwrite(&data->velocidade, sizeof(int), 1, arquivoSaida);
    fwrite(&data->unidadeMedida, sizeof(char), 1, arquivoSaida);
}

int t1_data_read(t1DataReg* data, FILE* arquivoEntrada)
{
    if(fread(&data->removido, sizeof(char), 1, arquivoEntrada) != 1)
        return 0;

    fread(&data->encadeamentoPilha, sizeof(int), 1, arquivoEntrada);
    fread(&data->idPoPs, sizeof(int), 1, arquivoEntrada);
    fread(&data->idPoPsConectado, sizeof(int), 1, arquivoEntrada);
    fread(&data->velocidade, sizeof(int), 1, arquivoEntrada);
    fread(&data->unidadeMedida, sizeof(char), 1, arquivoEntrada);

    return 1;
}