#include <iostream>
#include "endereco.h"
#include "logradouro.h"
using namespace std;

int main() {
   cout << "=== TESTE TAD LOGRADOURO ===" << endl << endl;
   
   // Criar logradouro
   Logradouro* log1 = new Logradouro(34099, "AVE FAZENDA VELHA");
   
   // Adicionar 3 endereços (do input)
   string linha1 = "03409900805;34099;AVE;FAZENDA VELHA;805;Jardim Felicidade;NORTE;31742497;612386.115549229;7807139.255003010";
   string linha2 = "03409900615;34099;AVE;FAZENDA VELHA;615;Jardim Felicidade;NORTE;31742497;612293.341077555;7807320.199156330";
   string linha3 = "03409900504;34099;AVE;FAZENDA VELHA;504;Jardim Felicidade;NORTE;31742630;612137.386580276;7807342.884683320";
   
   Endereco* e1 = Endereco::criarDeLinha(linha1);
   Endereco* e2 = Endereco::criarDeLinha(linha2);
   Endereco* e3 = Endereco::criarDeLinha(linha3);
   
   log1->adicionarEndereco(e1);
   log1->adicionarEndereco(e2);
   log1->adicionarEndereco(e3);
   
   // Calcular médias
   log1->calcularCoordenadasMedias();
   
   // Imprimir
   log1->imprimir();
   
   // Testar distância
   double latOrigem = 608452.773931765;
   double longOrigem = 7808105.782629484;
   double distancia = log1->calcularDistancia(latOrigem, longOrigem);
   
   cout << "\nDistância até origem: " << distancia << endl;
   
   delete log1;
   
   cout << "\n✅ TAD Logradouro funcionando!" << endl;
   return 0;
}