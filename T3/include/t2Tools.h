#ifndef T2_TOOLS_H
#define T2_TOOLS_H

#include "ordenationTools.h"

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

typedef struct {

    t2DataReg *data;
    int size;
    int capacity;
} t2MinHeap;

t2HeaderReg t2_header_init();

void t2_header_read(t2HeaderReg* header, FILE* arquivoEntrada);

int t2_read_func_init(char* arquivo, FILE** f, t2HeaderReg* header);

t2MinHeap* t2_min_heap_create(int capacity);

void t2_min_heap_insert(t2MinHeap *heap, t2DataReg reg, argsOrd* args, int n);

t2DataReg t2_min_heap_extract(t2MinHeap *heap, argsOrd* args, int n);

int t2Ord(const t2DataReg *a, const t2DataReg *b, const argsOrd *args, int n);

int t2FileOrd(const char *arqEntrada, const char *arqSaida, argsOrd* args, int n);

#endif