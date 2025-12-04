#include <iostream>
#include "endereco.h"
#include "logradouro.h"
#include "palavra.h"
#include "consulta.h"
using namespace std;

int main() {
   cout << "=== TESTE TAD CONSULTA ===" << endl << endl;
   
   // Criar índice de palavras
   IndicePalavras* indice = new IndicePalavras();
   
   // Criar tabela de logradouros
   TabelaLogradouros* tabelaLog = new TabelaLogradouros();
   
   // Criar logradouros do exemplo
   Logradouro* log1 = new Logradouro(11640, "CALDEIRA BRANT");
   log1->adicionarEndereco(new Endereco("ID1", 11640, "RUA", "CALDEIRA BRANT", 
                                        10, "Bairro", "LESTE", "30000", 
                                        612357.36, 7798133.89));
   log1->calcularCoordenadasMedias();
   tabelaLog->inserir(11640, log1);
   indice->inserir("CALDEIRA", 11640);
   indice->inserir("BRANT", 11640);
   
   Logradouro* log2 = new Logradouro(22023, "JOAO EDMUNDO CALDEIRA BRANT");
   log2->adicionarEndereco(new Endereco("ID2", 22023, "RUA", "JOAO EDMUNDO CALDEIRA BRANT", 
                                        14, "Bairro", "PAMPULHA", "31710", 
                                        608671.54, 7806139.36));
   log2->calcularCoordenadasMedias();
   tabelaLog->inserir(22023, log2);
   indice->inserir("JOAO", 22023);
   indice->inserir("EDMUNDO", 22023);
   indice->inserir("CALDEIRA", 22023);
   indice->inserir("BRANT", 22023);
   
   Logradouro* log3 = new Logradouro(104593, "BRANT HORTA");
   log3->adicionarEndereco(new Endereco("ID3", 104593, "RUA", "BRANT HORTA", 
                                        32, "Bairro", "VENDA NOVA", "31660", 
                                        605657.35, 7810763.83));
   log3->calcularCoordenadasMedias();
   tabelaLog->inserir(104593, log3);
   indice->inserir("BRANT", 104593);
   indice->inserir("HORTA", 104593);
   
   // Criar consulta: "CALDEIRA BRANT"
   Consulta* consulta = new Consulta(1, "CALDEIRA BRANT", 
                                     606526.987402, 7808523.765932, 3);
   
   cout << "Processando consulta: 'CALDEIRA BRANT'" << endl;
   cout << "Origem: (606526.987402, 7808523.765932)" << endl;
   cout << "Max respostas: 3" << endl << endl;
   
   // Processar consulta
   NoLogradouroDistancia* resultados = consulta->processar(indice, tabelaLog);
   
   // Imprimir resultados
   if (resultados == nullptr) {
       cout << "Nenhum resultado encontrado." << endl;
   } else {
       cout << "=== RESULTADOS ===" << endl;
       int count = 0;
       NoLogradouroDistancia* atual = resultados;
       
       while (atual != nullptr && count < 3) {
           cout << "IdLog: " << atual->item->logradouro->getIdLog() 
                << " | Nome: " << atual->item->logradouro->getNomeCompleto()
                << " | Distância: " << atual->item->distancia << endl;
           atual = atual->proximo;
           count++;
       }
       
       Consulta::liberarResultados(resultados);
   }
   
   delete consulta;
   delete log1;
   delete log2;
   delete log3;
   delete indice;
   delete tabelaLog;
   
   cout << "\n✅ TAD Consulta funcionando!" << endl;
   return 0;
}