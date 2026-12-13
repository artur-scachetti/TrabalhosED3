#ifndef T1_TOOLS_H
#define T1_TOOLS_H

#include "generalTools.h"
#include "ordenationTools.h"

/** Refere-se ao número de bytes presentes em um registro de dados
 *  removido + tamanhoPilha + idPoPs + idPoPsConectado + velocidade + unidadeMedida
 *      1    +       4      +    4   +         4       +      4     +       1       =  18
 */ 
#define T1_BYTES_PER_REG       18

/** Refere-se ao número de bytes presentes em um registro de header
 *  status + topoPilha + proxRRN + nroRegRem + nroPares
 *    1    +     4     +   4     +     4     +    4      =  17
 */
#define T1_BYTES_PER_HEADER    17

typedef struct 
{
    char status; /**< Indica se o arquivo está consistente ('1') ou não ('0') */
    int topoPilha; /**< RRN do registro removido mais recente (-1 caso não haja) */
    int proxRRN;  /**< Próximo RRN disponível */
    int nroRegRem; /**< Número de registros marcados como removidos */
    int nroPares; /**< Número de pares idPoPs e idPoPsConectado (número de registros distintos) */
} t1HeaderReg;

typedef struct 
{
    char removido; /**< Indica se o registro está removido ('1') ou não ('0') */
    int encadeamentoPilha; /**< RRN do próximo registro removido */
    int idPoPs; /**< ID do PoPs */
    int idPoPsConectado; /**< ID do PoPs Conectado */
    int velocidade; /**< Velocidade de transmissão */
    char unidadeMedida; /**< Um byte que indica a unidade utilizada*/
} t1DataReg;

typedef struct {

    t1DataReg *data;
    int size;
    int capacity;
} t1MinHeap;

t1HeaderReg t1_header_init();

int t1_header_read(t1HeaderReg* header, FILE* arquivoEntrada);

int t1_read_func_init(char* arquivo, FILE** f, t1HeaderReg* header);

void t1_data_write(const t1DataReg* data, FILE* arquivoSaida);

int t1_get_search_mode(char* nomeCampo);

t1MinHeap *t1_min_heap_create(int capacity);

void t1_min_heap_insert(t1MinHeap *heap, t1DataReg reg, char **criterios, int n);

t1DataReg t1_min_heap_extract(t1MinHeap *heap, char **criterios, int n);

int t1Ord(const t1DataReg *a, const t1DataReg *b, const argsOrd* args, int n);

int t1FileOrd(const char* arqEntrada, const char* arqSaida, argsOrd *args, int n);

#endif