/**
 * @file t2Tools.h
 * @brief Funções usadas para manipular arquivos e registros do trabalho 2.
 */
#ifndef T2_TOOLS_H
#define T2_TOOLS_H

#include <stdio.h>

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

/**
 * @brief Inicializa o cabeçalho de um arquivo do T2.
 */
t2HeaderReg t2_header_init();

/**
 * @brief Lê e valida o cabeçalho de um arquivo do T2.
 *
 * @param[out] header Cabeçalho lido.
 * @param[in] arquivoEntrada Arquivo binário de entrada.
 */
int t2_header_read(t2HeaderReg* header, FILE* arquivoEntrada);

/**
 * @brief Grava o cabeçalho de um arquivo do T2.
 *
 * @param[in] header Cabeçalho a ser escrito.
 * @param[out] arquivoSaida Arquivo que recebe o cabeçalho.
 */
void t2_header_write(const t2HeaderReg* header, FILE* arquivoSaida);

/**
 * @brief Calcula e atualiza o tamanho de um registro do T2.
 *
 * @param[in,out] data Registro cujo tamanho será atualizado.
 */
void t2_contaTam(t2DataReg* data);

/**
 * @brief Libera os campos variáveis de um registro do T2.
 *
 * @param[in,out] data Registro cujos nomes serão liberados.
 */
void t2_free_data_reg(t2DataReg* data);

/**
 * @brief Grava um registro de dados do T2.
 *
 * @param[in] data Registro a ser escrito.
 * @param[out] arquivoSaida Arquivo que recebe o registro.
 */
void t2_data_write(const t2DataReg* data, FILE* arquivoSaida);

/**
 * @brief Lê um campo variável até encontrar o delimitador.
 *
 * @param[in] arquivoEntrada Arquivo binário de entrada.
 * @param[out] field Ponteiro que recebe a string lida.
 * @param[in,out] total_read_bytes Contagem dos bytes lidos.
 */
void read_single_var_field(FILE* arquivoEntrada, char** field, int* total_read_bytes);

/**
 * @brief Lê os campos variáveis e ignora o preenchimento restante.
 *
 * @param[in,out] data Registro que recebe os campos lidos.
 * @param[in] arquivoEntrada Arquivo binário de entrada.
 * @param[in] alr_bytes_read Quantidade de bytes já lidos.
 */
void read_all_var_fields(t2DataReg* data, FILE* arquivoEntrada, int alr_bytes_read);

/**
 * @brief Lê um registro de dados do T2.
 *
 * @param[out] data Registro lido.
 * @param[in] arquivoEntrada Arquivo binário de entrada.
 */
int t2_data_read(t2DataReg* data, FILE* arquivoEntrada);

/**
 * @brief Abre e valida um arquivo binário do T2.
 *
 * @param[in] arquivo Nome do arquivo a abrir.
 * @param[out] f Ponteiro que recebe o arquivo aberto.
 * @param[out] header Cabeçalho lido do arquivo.
 */
int t2_read_func_init(char* arquivo, FILE** f, t2HeaderReg* header);

#endif