/**
 * @file func.h
 * @brief Assinaturas das funcionalidades disponíveis no Trabalho 3.
 *
 * 
 * @file  func.h
 * @brief Implementação das funcionalidades do trabalho.
 * 
 * Este módulo fornece as funcionalidades específicas solicitadas
 * nas especificações do trabalho, seus nomes correspondem exatamente
 * ao descrito no trabalho ("func1" corresponde à funcionalidade 1 do
 * documento).
 * 
 **/

#ifndef FUNC_H
#define FUNC_H

#include "ordenationTools.h"
#include "generalTools.h"
#include "t1Tools.h"
#include "t2Tools.h"
#include "fornecidas.h"

/**
 * @brief Ordena os registros de um arquivo binário.
 *
 * @param[in] arqEntrada Arquivo binário de entrada.
 * @param[in] tipoArquivo Indica se o arquivo é do T1 ou T2.
 * @param[out] arqSaida Arquivo binário ordenado gerado.
 * @param[in,out] args Critérios de ordenação e seus modos.
 * @param[in] n Quantidade de critérios de ordenação.
 */
void func15(char *arqEntrada, int tipoArquivo, char *arqSaida, argsOrd *args, int n);

/**
 * @brief Realiza a junção dos arquivos de PoPs e conexões.
 *
 * @param[in] arqEntrada1 Arquivo de PoPs ordenado.
 * @param[in] nomeCampo1 Campo de junção do primeiro arquivo.
 * @param[in] arqEntrada2 Arquivo de conexões ordenado.
 * @param[in] nomeCampo2 Campo de junção do segundo arquivo.
 */
void func16(const char *arqEntrada1, const char *nomeCampo1, const char *arqEntrada2, const char *nomeCampo2);

/**
 * @brief Gera um grafo a partir de arquivos binários, e escreve a lista gerada.
 * 
 * @param[in] arqEntrada1 Arquivo de PoPs ordenado.
 * @param[in] nomeCampo1 Campo de junção do primeiro arquivo.
 * @param[in] arqEntrada2 Arquivo de conexões ordenado.
 * @param[in] nomeCampo2 Campo de junção do segundo arquivo.
 */
void func17(const char *arqEntrada1, const char *nomeCampo1, const char *arqEntrada2, const char *nomeCampo2);

/**
 * @brief Conta os ciclos simples do grafo de PoPs.
 *
 * @param[in] arquivoEntrada1 Arquivo binário de PoPs.
 * @param[in] nomeCampo1 Campo de junção dos PoPs.
 * @param[in] arquivoEntrada2 Arquivo binário de conexões.
 * @param[in] nomeCampo2 Campo de junção das conexões.
 */
void func18(char *arquivoEntrada1, char *nomeCampo1, char *arquivoEntrada2, char *nomeCampo2);

/**
 * @brief Calcula o fluxo máximo entre pares de PoPs.
 *
 * @param[in] arquivoEntrada1 Arquivo binário de PoPs.
 * @param[in] nomeCampo1 Campo de junção dos PoPs.
 * @param[in] arquivoEntrada2 Arquivo binário de conexões.
 * @param[in] nomeCampo2 Campo de junção das conexões.
 * @param[in] n Quantidade de consultas.
 */
void func19(char* arquivoEntrada1, char* nomeCampo1, char* arquivoEntrada2, char* nomeCampo2, int n);

/**
 * @brief Calcula caminhos mínimos com parada obrigatória.
 *
 * @param[in] arquivoEntrada1 Arquivo binário de PoPs.
 * @param[in] nomeCampo1 Campo de junção dos PoPs.
 * @param[in] arquivoEntrada2 Arquivo binário de conexões.
 * @param[in] nomeCampo2 Campo de junção das conexões.
 * @param[in] n Quantidade de consultas.
 */
void func20(char* arquivoEntrada1, char* nomeCampo1, char* arquivoEntrada2, char* nomeCampo2, int n);

#endif
