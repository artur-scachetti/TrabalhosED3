#ifndef T2_TOOLS_H
#define T2_TOOLS_H

#include "generalTools.h"

typedef struct 
{
    char status; /**< Indica se o arquivo está consistente ('1') ou não ('0') */
    long long int topoPilha; /**< RRN do maior registro removido (-1 caso não haja) */
    long long int proxOff;  /**< Próximo RRN disponível */
    int nroRegRem; /**< Número de registros marcados como removidos */
    int nroPoPs; /**< Número de pares idPoPs e idPoPsConectado (número de registros distintos) */

} t2HeaderReg;

typedef struct 
{
    char removido; /**< Indica se o registro está removido ('1') ou não ('0') */
    int tamanhoRegistro; /**< Número de bytes do registro */
    long long int encadeamentoLista; /**< Byteoffset do próximo registro removido */
    int idPoPs; /**< ID do PoPs */
    char siglaPais[2]; /**< Sigla do país */
    char* nomePops; /**< Nome do Pops */
    char* nomePais; /**< Nome do pais */
} t2DataReg;

t2HeaderReg t2_header_init();

int t2_header_read(t2HeaderReg* header, FILE* arquivoEntrada);

void t2_header_write(const t2HeaderReg* header, FILE* arquivoSaida);

void t2_contaTam(t2DataReg* data);

void t2_free_data_reg(t2DataReg* data);

void t2_data_write(const t2DataReg* data, FILE* arquivoSaida);

void read_single_var_field(FILE* arquivoEntrada, char** field, int* total_read_bytes);

void read_all_var_fields(t2DataReg* data, FILE* arquivoEntrada, int alr_bytes_read);

int t2_data_read(t2DataReg* data, FILE* arquivoEntrada);

int t2_read_func_init(char* arquivo, FILE** f, t2HeaderReg* header);

#endif