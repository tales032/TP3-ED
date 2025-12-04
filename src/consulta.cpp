#include "consulta.h"
#include <iostream>
#include <sstream>
#include <cctype>


TabelaLogradouros::TabelaLogradouros() {
   for (int i = 0; i < TAMANHO_TABELA; i++) {
       tabela[i] = nullptr;
   }
}

TabelaLogradouros::~TabelaLogradouros() {
   for (int i = 0; i < TAMANHO_TABELA; i++) {
       NoHash* atual = tabela[i];
       while (atual != nullptr) {
           NoHash* proximo = atual->proximo;
           delete atual;
           atual = proximo;
       }
   }
}

int TabelaLogradouros::funcaoHash(int idLog) {
   return idLog % TAMANHO_TABELA;
}

void TabelaLogradouros::inserir(int idLog, Logradouro* logradouro) {
   int indice = funcaoHash(idLog);
   NoHash* novoNo = new NoHash(idLog, logradouro);
   novoNo->proximo = tabela[indice];
   tabela[indice] = novoNo;
}

Logradouro* TabelaLogradouros::buscar(int idLog) {
   int indice = funcaoHash(idLog);
   NoHash* atual = tabela[indice];
   
   while (atual != nullptr) {
       if (atual->idLog == idLog) {
           return atual->logradouro;
       }
       atual = atual->proximo;
   }
   
   return nullptr;
}

// ==================== CONSULTA ====================

Consulta::Consulta(int id, string texto, double lat, double longitude, int maxResp)
   : idConsulta(id), textoConsulta(texto), latOrigem(lat), 
     longOrigem(longitude), maxRespostas(maxResp) {
}

Consulta::~Consulta() {
}

int Consulta::getIdConsulta() const {
   return idConsulta;
}

// Extrair palavras da consulta (separadas por espaço)
string* Consulta::extrairPalavras(string texto, int& quantidade) {
   // Contar palavras
   stringstream ss(texto);
   string palavra;
   quantidade = 0;
   
   while (ss >> palavra) {
       quantidade++;
   }
   
   if (quantidade == 0) {
       return nullptr;
   }
   
   // Criar array de palavras
   string* palavras = new string[quantidade];
   
   // Extrair palavras
   ss.clear();
   ss.str(texto);
   int i = 0;
   
   while (ss >> palavra) {
       // Converter para maiúsculas (normalização)
       for (size_t j = 0; j < palavra.length(); j++) {
           palavra[j] = toupper(palavra[j]);
       }
       palavras[i++] = palavra;
   }
   
   return palavras;
}

// Verificar se IdLog está na lista
bool Consulta::contemIdLog(NoIdLog* lista, int idLog) {
   NoIdLog* atual = lista;
   while (atual != nullptr) {
       if (atual->idLog == idLog) {
           return true;
       }
       atual = atual->proximo;
   }
   return false;
}

// Fazer interseção de listas (logradouros que contêm TODAS as palavras)
NoIdLog* Consulta::intersecaoListas(NoIdLog** listas, int quantidade) {
   if (quantidade == 0 || listas[0] == nullptr) {
       return nullptr;
   }
   
   NoIdLog* resultado = nullptr;
   NoIdLog* ultimoResultado = nullptr;
   
   // Para cada idLog da primeira lista
   NoIdLog* atual = listas[0];
   while (atual != nullptr) {
       int idLog = atual->idLog;
       bool estaNasTodas = true;
       
       // Verificar se está em todas as outras listas
       for (int i = 1; i < quantidade; i++) {
           if (!contemIdLog(listas[i], idLog)) {
               estaNasTodas = false;
               break;
           }
       }
       
       // Se está em todas, adicionar no resultado
       if (estaNasTodas) {
           NoIdLog* novoNo = new NoIdLog(idLog);
           
           if (resultado == nullptr) {
               resultado = novoNo;
               ultimoResultado = novoNo;
           } else {
               ultimoResultado->proximo = novoNo;
               ultimoResultado = novoNo;
           }
       }
       
       atual = atual->proximo;
   }
   
   return resultado;
}

// Ordenar por distância usando Insertion Sort
void Consulta::ordenarPorDistancia(NoLogradouroDistancia*& lista) {
   if (lista == nullptr || lista->proximo == nullptr) {
       return;
   }
   
   NoLogradouroDistancia* ordenada = nullptr;
   NoLogradouroDistancia* atual = lista;
   
   while (atual != nullptr) {
       NoLogradouroDistancia* proximo = atual->proximo;
       
       // Inserir 'atual' na posição correta da lista ordenada
       if (ordenada == nullptr || atual->item->distancia < ordenada->item->distancia) {
           atual->proximo = ordenada;
           ordenada = atual;
       } else {
           NoLogradouroDistancia* temp = ordenada;
           while (temp->proximo != nullptr && 
                  temp->proximo->item->distancia < atual->item->distancia) {
               temp = temp->proximo;
           }
           atual->proximo = temp->proximo;
           temp->proximo = atual;
       }
       
       atual = proximo;
   }
   
   lista = ordenada;
}

// Processar consulta
NoLogradouroDistancia* Consulta::processar(IndicePalavras* indice, 
                                          TabelaLogradouros* tabelaLog) {
   // 1. Extrair palavras da consulta
   int numPalavras = 0;
   string* palavras = extrairPalavras(textoConsulta, numPalavras);
   
   if (palavras == nullptr) {
       return nullptr;
   }
   
   // 2. Buscar listas de IdLog para cada palavra
   NoIdLog** listas = new NoIdLog*[numPalavras];
   
   for (int i = 0; i < numPalavras; i++) {
       listas[i] = indice->buscar(palavras[i]);
       
       // Se alguma palavra não existe, nenhum resultado
       if (listas[i] == nullptr) {
           delete[] palavras;
           delete[] listas;
           return nullptr;
       }
   }
   
   // 3. Fazer interseção das listas
   NoIdLog* idLogsResultado = intersecaoListas(listas, numPalavras);
   
   delete[] palavras;
   delete[] listas;
   
   if (idLogsResultado == nullptr) {
       return nullptr;
   }
   
   // 4. Calcular distâncias e criar lista de resultados
   NoLogradouroDistancia* resultados = nullptr;
   NoLogradouroDistancia* ultimoResultado = nullptr;
   
   NoIdLog* atual = idLogsResultado;
   while (atual != nullptr) {
       Logradouro* log = tabelaLog->buscar(atual->idLog);
       
       if (log != nullptr) {
           double distancia = log->calcularDistancia(latOrigem, longOrigem);
           LogradouroDistancia* ld = new LogradouroDistancia(log, distancia);
           NoLogradouroDistancia* novoNo = new NoLogradouroDistancia(ld);
           
           if (resultados == nullptr) {
               resultados = novoNo;
               ultimoResultado = novoNo;
           } else {
               ultimoResultado->proximo = novoNo;
               ultimoResultado = novoNo;
           }
       }
       
       atual = atual->proximo;
   }
   
   // Liberar lista de idLogs
   atual = idLogsResultado;
   while (atual != nullptr) {
       NoIdLog* proximo = atual->proximo;
       delete atual;
       atual = proximo;
   }
   
   // 5. Ordenar por distância
   ordenarPorDistancia(resultados);
   
   return resultados;
}

// Liberar lista de resultados
void Consulta::liberarResultados(NoLogradouroDistancia* lista) {
   NoLogradouroDistancia* atual = lista;
   while (atual != nullptr) {
       NoLogradouroDistancia* proximo = atual->proximo;
       delete atual->item;
       delete atual;
       atual = proximo;
   }
}