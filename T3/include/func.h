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
 * 
 */
void func15(char *arqEntrada, int tipoArquivo, char *arqSaida, argsOrd *args, int n);

/**
 * 
 */
void func16(const char *arqEntrada1, const char *nomeCampo1, const char *arqEntrada2, const char *nomeCampo2);

void func17(const char *arqEntrada1, const char *nomeCampo1, const char *arqEntrada2, const char *nomeCampo2);

/**
 * 
 */
void func18(char *arquivoEntrada1, char *nomeCampo1, char *arquivoEntrada2, char *nomeCampo2);

/**
 * 
 */
void func19(char* arquivoEntrada1, char* nomeCampo1, char* arquivoEntrada2, char* nomeCampo2, int n);

#endif
