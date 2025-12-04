#include <iostream>
#include <sstream>
#include "endereco.h"
#include "logradouro.h"
#include "palavra.h"
using namespace std;

int main() {
   cout << "=== TESTE TAD PALAVRA (AVL) ===" << endl << endl;
   
   IndicePalavras* indice = new IndicePalavras();
   
   // Simular indexação do exemplo do PDF (Figura 4)
   // Logradouro: "CALDEIRA BRANT" (IdLog: 11640)
   indice->inserir("CALDEIRA", 11640);
   indice->inserir("BRANT", 11640);
   
   // Logradouro: "JOAO EDMUNDO CALDEIRA BRANT" (IdLog: 22023)
   indice->inserir("JOAO", 22023);
   indice->inserir("EDMUNDO", 22023);
   indice->inserir("CALDEIRA", 22023);
   indice->inserir("BRANT", 22023);
   
   // Logradouro: "VINICIUS CALDEIRA BRANT" (IdLog: 303884)
   indice->inserir("VINICIUS", 303884);
   indice->inserir("CALDEIRA", 303884);
   indice->inserir("BRANT", 303884);
   
   // Logradouro: "BRANT HORTA" (IdLog: 104593)
   indice->inserir("BRANT", 104593);
   indice->inserir("HORTA", 104593);
   
   // Imprimir índice completo
   indice->imprimir();
   
   cout << "\n=== TESTE DE BUSCA ===" << endl;
   
   // Buscar palavra "BRANT"
   cout << "\nBuscando 'BRANT':" << endl;
   NoIdLog* lista = indice->buscar("BRANT");
   if (lista != nullptr) {
       cout << "Logradouros encontrados: ";
       while (lista != nullptr) {
           cout << lista->idLog;
           if (lista->proximo != nullptr) cout << ", ";
           lista = lista->proximo;
       }
       cout << endl;
   } else {
       cout << "Nenhum logradouro encontrado." << endl;
   }
   
   // Buscar palavra "CALDEIRA"
   cout << "\nBuscando 'CALDEIRA':" << endl;
   lista = indice->buscar("CALDEIRA");
   if (lista != nullptr) {
       cout << "Logradouros encontrados: ";
       while (lista != nullptr) {
           cout << lista->idLog;
           if (lista->proximo != nullptr) cout << ", ";
           lista = lista->proximo;
       }
       cout << endl;
   }
   
   // Buscar palavra inexistente
   cout << "\nBuscando 'INEXISTENTE':" << endl;
   lista = indice->buscar("INEXISTENTE");
   if (lista == nullptr) {
       cout << "Palavra não encontrada (correto!)." << endl;
   }
   
   delete indice;
   
   cout << "\n✅ TAD Palavra (AVL) funcionando!" << endl;
   return 0;
}