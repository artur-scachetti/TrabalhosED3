#include "t2Tools.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

t2HeaderReg t2_header_init()
{
    t2HeaderReg header;

    header.status = '0';
    header.topoPilha = -1;
    header.proxOff = 0;
    header.nroRegRem = 0;
    header.nroPoPs = 0;

    return header;
}

static void consume_trash(FILE* arquivo, int quantidade)
{
    if (quantidade > 0)
        fseek(arquivo, quantidade, SEEK_CUR);
}

int t2_header_read(t2HeaderReg* header, FILE* arquivoEntrada)
{
    if (fread(&header->status, sizeof(char), 1, arquivoEntrada) != 1 ||
        fread(&header->topoPilha, sizeof(long long int), 1, arquivoEntrada) != 1 ||
        fread(&header->proxOff, sizeof(long long int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroRegRem, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroPoPs, sizeof(int), 1, arquivoEntrada) != 1)
        return 0;

    return header->status == '1';
}

void t2_header_write(const t2HeaderReg* header, FILE* arquivoSaida)
{
    fwrite(&header->status, sizeof(char), 1, arquivoSaida);
    fwrite(&header->topoPilha, sizeof(long long int), 1, arquivoSaida);
    fwrite(&header->proxOff, sizeof(long long int), 1, arquivoSaida);
    fwrite(&header->nroRegRem, sizeof(int), 1, arquivoSaida);
    fwrite(&header->nroPoPs, sizeof(int), 1, arquivoSaida);
}

void t2_contaTam(t2DataReg* data)
{
    data->tamanhoRegistro = 21 + (int)strlen(data->nomePops) + (int)strlen(data->nomePais);
}

void t2_free_data_reg(t2DataReg* data) {

    if (data->nomePops != NULL) {

        free(data->nomePops);
        data->nomePops = NULL;
    }

    if (data->nomePais != NULL) {

        free(data->nomePais);
        data->nomePais = NULL;
    }
}

void t2_data_write(const t2DataReg* data, FILE* arquivoSaida)
{
    // Escrita dos registros fixos
    fwrite(&data->removido, sizeof(char), 1, arquivoSaida);
    fwrite(&data->tamanhoRegistro, sizeof(int), 1, arquivoSaida);
    fwrite(&data->encadeamentoLista, sizeof(long long int), 1, arquivoSaida);
    fwrite(&data->idPoPs, sizeof(int), 1, arquivoSaida);
    fwrite(&data->siglaPais, sizeof(char), 2, arquivoSaida);

    // Escrita dos registros variáveis
    fwrite(data->nomePops, sizeof(char), strlen(data->nomePops), arquivoSaida);
    fwrite("|", sizeof(char), 1, arquivoSaida);
    fwrite(data->nomePais, sizeof(char), strlen(data->nomePais), arquivoSaida);
    fwrite("|", sizeof(char), 1, arquivoSaida);

    int bytes_written = 19 + strlen(data->nomePops) + strlen(data->nomePais) + 2;

    char trash = '$';
    while (bytes_written < data->tamanhoRegistro) {
        fwrite(&trash, sizeof(char), 1, arquivoSaida);
        bytes_written++;
    }
}

void read_single_var_field(FILE* arquivoEntrada, char** field, int* total_read_bytes) {
    char byte;
    int mem_alloc = 16;
    int i = 0;

    //Aloca tamanho inicial dinâmico
    *field = (char*) malloc(mem_alloc * sizeof(char));

    ///Lê o campo caractere a caractere até encontrar o '|'.
    while (fread(&byte, sizeof(char), 1, arquivoEntrada) == 1) {
        (*total_read_bytes)++;
        
        if (byte == '|') break;
        
        (*field)[i] = byte;
        i++;

        //Se passar da capacidade, realoca o dobro
        if (i >= mem_alloc) {
            mem_alloc *= 2;
            *field = (char*) realloc(*field, mem_alloc * sizeof(char));
        }
    }
    
    //Transforma em string válida
    (*field)[i] = '\0';
}

void read_all_var_fields(t2DataReg* data, FILE* arquivoEntrada, int alr_bytes_read) {
    
    int bytes_read = alr_bytes_read;

    //Percorre nomePops
    read_single_var_field(arquivoEntrada, &data->nomePops, &bytes_read);

    //Percorre nomePais
    read_single_var_field(arquivoEntrada, &data->nomePais, &bytes_read);

    //Consome o lixo restante
    consume_trash(arquivoEntrada, data->tamanhoRegistro - bytes_read);
}

int t2_data_read(t2DataReg* data, FILE* arquivoEntrada)
{
    data->nomePops = NULL;
    data->nomePais = NULL;

    if(fread(&data->removido, sizeof(char), 1, arquivoEntrada) != 1)
        return 0;

    fread(&data->tamanhoRegistro, sizeof(int), 1, arquivoEntrada);
    fread(&data->encadeamentoLista, sizeof(long long int), 1, arquivoEntrada);
    fread(&data->idPoPs, sizeof(int), 1, arquivoEntrada);
    fread(&data->siglaPais, sizeof(char), 2, arquivoEntrada);

    if(data->removido == '1'){

        consume_trash(arquivoEntrada, data->tamanhoRegistro - 19);
        return 1;
    }
    
    read_all_var_fields(data, arquivoEntrada, 19);

    return 1;
}


int t2_read_func_init(char* arquivo, FILE** f, t2HeaderReg* header)
{
    *f = fopen(arquivo, "rb");
    if (*f == NULL)
        return 0;

    if (!t2_header_read(header, *f)) {
        fclose(*f);
        *f = NULL;
        return 0;
    }
    return 1;
}
