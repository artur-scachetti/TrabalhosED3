/**
 * @file t1Tools.h
 * @brief Funções usadas para manipular arquivos e registros do trabalho 1.
 */
#ifndef T1_TOOLS_H
#define T1_TOOLS_H

#include <stdio.h>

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

/**
 * @brief Inicializa o cabeçalho de um arquivo do T1.
 */
t1HeaderReg t1_header_init();

/**
 * @brief Grava o cabeçalho de um arquivo do T1.
 *
 * @param[in] header Cabeçalho a ser escrito.
 * @param[out] arquivoSaida Arquivo que recebe o cabeçalho.
 */
void t1_header_write(const t1HeaderReg* header, FILE* arquivoSaida);

/**
 * @brief Lê e valida o cabeçalho de um arquivo do T1.
 *
 * @param[out] header Cabeçalho lido.
 * @param[in] arquivoEntrada Arquivo binário de entrada.
 */
int t1_header_read(t1HeaderReg* header, FILE* arquivoEntrada);

/**
 * @brief Abre e valida um arquivo binário do T1.
 *
 * @param[in] arquivo Nome do arquivo a abrir.
 * @param[out] f Ponteiro que recebe o arquivo aberto.
 * @param[out] header Cabeçalho lido do arquivo.
 */
int t1_read_func_init(char* arquivo, FILE** f, t1HeaderReg* header);

/**
 * @brief Grava um registro de dados do T1.
 *
 * @param[in] data Registro a ser escrito.
 * @param[out] arquivoSaida Arquivo que recebe o registro.
 */
void t1_data_write(const t1DataReg* data, FILE* arquivoSaida);

/**
 * @brief Lê um registro de dados do T1.
 *
 * @param[out] data Registro lido.
 * @param[in] arquivoEntrada Arquivo binário de entrada.
 */
int t1_data_read(t1DataReg* data, FILE* arquivoEntrada);

#endif