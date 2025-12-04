#ifndef CONSULTA_H
#define CONSULTA_H

#include <string>
#include "palavra.h"
#include "logradouro.h"
using namespace std;

// Estrutura para armazenar logradouro + distância (para ordenação)
struct LogradouroDistancia {
   Logradouro* logradouro;
   double distancia;
   
   LogradouroDistancia(Logradouro* log, double dist) 
       : logradouro(log), distancia(dist) {}
};

// Nó de lista encadeada de LogradouroDistancia
struct NoLogradouroDistancia {
   LogradouroDistancia* item;
   NoLogradouroDistancia* proximo;
   
   NoLogradouroDistancia(LogradouroDistancia* ld) 
       : item(ld), proximo(nullptr) {}
};

// Hash table simples para armazenar logradouros (IdLog -> Logradouro*)
struct NoHash {
   int idLog;
   Logradouro* logradouro;
   NoHash* proximo;
   
   NoHash(int id, Logradouro* log) 
       : idLog(id), logradouro(log), proximo(nullptr) {}
};

class TabelaLogradouros {
private:
   static const int TAMANHO_TABELA = 1000;
   NoHash* tabela[TAMANHO_TABELA];
   
   int funcaoHash(int idLog);
   
public:
   TabelaLogradouros();
   ~TabelaLogradouros();
   
   void inserir(int idLog, Logradouro* logradouro);
   Logradouro* buscar(int idLog);
};

class Consulta {
private:
   int idConsulta;
   string textoConsulta;
   double latOrigem;
   double longOrigem;
   int maxRespostas;
   
   // Extrair palavras da consulta
   string* extrairPalavras(string texto, int& quantidade);
   
   // Fazer interseção de listas de IdLog
   NoIdLog* intersecaoListas(NoIdLog** listas, int quantidade);
   
   // Verificar se IdLog está na lista
   bool contemIdLog(NoIdLog* lista, int idLog);
   
   // Ordenar lista de logradouros por distância (Insertion Sort)
   void ordenarPorDistancia(NoLogradouroDistancia*& lista);
   
public:
   // Construtor
   Consulta(int id, string texto, double lat, double longitude, int maxResp);
   
   // Destrutor
   ~Consulta();
   
   // Processar consulta
   NoLogradouroDistancia* processar(IndicePalavras* indice, 
                                    TabelaLogradouros* tabelaLog);
   
   // Getters
   int getIdConsulta() const;
   
   // Liberar lista de resultados
   static void liberarResultados(NoLogradouroDistancia* lista);
};

#endif