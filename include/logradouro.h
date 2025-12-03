#ifndef LOGRADOURO_H
#define LOGRADOURO_H

#include <string>
#include "endereco.h"
using namespace std;

// Estrutura de nó para lista encadeada de endereços
struct NoEndereco {
   Endereco* endereco;
   NoEndereco* proximo;
   
   NoEndereco(Endereco* end) : endereco(end), proximo(nullptr) {}
};

class Logradouro {
private:
   int idLog;
   string nomeCompleto;  // TipoLog + Log (ex: "RUA TESTE")
   double latMedia;
   double longMedia;
   int quantidadeEnderecos;
   
   NoEndereco* listaEnderecos;  // Lista encadeada de endereços
   
public:
   // Construtor
   Logradouro(int idLog, string nomeCompleto);
   
   // Destrutor
   ~Logradouro();
   
   // Adicionar endereço ao logradouro
   void adicionarEndereco(Endereco* endereco);
   
   // Calcular coordenadas médias
   void calcularCoordenadasMedias();
   
   // Calcular distância até um ponto (lat, long)
   double calcularDistancia(double latOrigem, double longOrigem) const;
   
   // Getters
   int getIdLog() const;
   string getNomeCompleto() const;
   double getLatMedia() const;
   double getLongMedia() const;
   int getQuantidadeEnderecos() const;
   
   // Debug
   void imprimir() const;
};

#endif