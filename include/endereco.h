#ifndef ENDERECO_H
#define ENDERECO_H
#include <string>
using namespace std;

class Endereco{
    private:
    string idEnd; //Alfanumerico, então é string
    int idLog;
    string tipoLog;
    string log;
    int num;
    string bairro;
    string regiao;
    string cep;
    double lat;
    double longitude;


    public:
      Endereco();
   
   // Construtor com parâmetros
   Endereco(string idEnd, int idLog, string tipoLog, string log, 
            int num, string bairro, string regiao, string cep, 
            double lat, double longitude);
   
   // Destrutor
   ~Endereco();
   
   // Getters
   string getIdEnd() const;
   int getIdLog() const;
   string getTipoLog() const;
   string getLog() const;
   int getNum() const;
   string getBairro() const;
   string getRegiao() const;
   string getCep() const;
   double getLat() const;
   double getLong() const;
   
   // Função auxiliar: criar endereço a partir de linha CSV
   static Endereco* criarDeLinha(string linha);
   
   // Função para imprimir (debug)
   void imprimir() const;
};



#endif  