#include "logradouro.h"
#include <iostream>
#include <cmath>

// Construtor
Logradouro::Logradouro(int idLog, string nomeCompleto)
   : idLog(idLog), nomeCompleto(nomeCompleto), latMedia(0.0), 
     longMedia(0.0), quantidadeEnderecos(0), listaEnderecos(nullptr) {
}

// Destrutor
Logradouro::~Logradouro() {
   // Liberar lista encadeada
   NoEndereco* atual = listaEnderecos;
   while (atual != nullptr) {
       NoEndereco* proximo = atual->proximo;
       delete atual->endereco;  // Libera o endereço
       delete atual;            // Libera o nó
       atual = proximo;
   }
}

// Adicionar endereço ao logradouro
void Logradouro::adicionarEndereco(Endereco* endereco) {
   NoEndereco* novoNo = new NoEndereco(endereco);
   
   // Adicionar no início da lista (mais eficiente)
   novoNo->proximo = listaEnderecos;
   listaEnderecos = novoNo;
   
   quantidadeEnderecos++;
}

// Calcular coordenadas médias
void Logradouro::calcularCoordenadasMedias() {
   if (quantidadeEnderecos == 0) {
       latMedia = 0.0;
       longMedia = 0.0;
       return;
   }
   
   double somaLat = 0.0;
   double somaLong = 0.0;
   
   NoEndereco* atual = listaEnderecos;
   while (atual != nullptr) {
       somaLat += atual->endereco->getLat();
       somaLong += atual->endereco->getLong();
       atual = atual->proximo;
   }
   
   latMedia = somaLat / quantidadeEnderecos;
   longMedia = somaLong / quantidadeEnderecos;
}

// Calcular distância euclidiana até um ponto
double Logradouro::calcularDistancia(double latOrigem, double longOrigem) const {
   double deltaLat = latMedia - latOrigem;
   double deltaLong = longMedia - longOrigem;
   return sqrt(deltaLat * deltaLat + deltaLong * deltaLong);
}

// Getters
int Logradouro::getIdLog() const {
   return idLog;
}

string Logradouro::getNomeCompleto() const {
   return nomeCompleto;
}

double Logradouro::getLatMedia() const {
   return latMedia;
}

double Logradouro::getLongMedia() const {
   return longMedia;
}

int Logradouro::getQuantidadeEnderecos() const {
   return quantidadeEnderecos;
}

// Debug
void Logradouro::imprimir() const {
   cout << "=== LOGRADOURO ===" << endl;
   cout << "IdLog: " << idLog << endl;
   cout << "Nome: " << nomeCompleto << endl;
   cout << "Lat Média: " << latMedia << endl;
   cout << "Long Média: " << longMedia << endl;
   cout << "Quantidade Endereços: " << quantidadeEnderecos << endl;
}