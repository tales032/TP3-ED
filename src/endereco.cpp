#include "endereco.h"
#include <iostream>
#include <sstream>

// Construtor padrão
Endereco::Endereco() 
: idEnd(""), idLog(0), tipoLog(""), log(""), num(0), 
  bairro(""), regiao(""), cep(""), lat(0.0), longitude(0.0) {
}

// Construtor com parâmetros
Endereco::Endereco(string idEnd, int idLog, string tipoLog, string log, 
               int num, string bairro, string regiao, string cep, 
               double lat, double longitude) 
: idEnd(idEnd), idLog(idLog), tipoLog(tipoLog), log(log), 
  num(num), bairro(bairro), regiao(regiao), cep(cep), 
  lat(lat), longitude(longitude) {
}

// Destructor
Endereco::~Endereco() {

}

// Getters
string Endereco::getIdEnd() const{ 
    return idEnd; 
}
int Endereco::getIdLog() const{
    return idLog;
}
string Endereco::getTipoLog() const{ 
    return tipoLog; 
}
string Endereco::getLog() const {
    return log; 
}
int Endereco::getNum() const{
    return num; 
}
string Endereco::getBairro() const{ 
    return bairro; 
}
string Endereco::getRegiao() const{ 
    return regiao; 
}
string Endereco::getCep() const{ 
    return cep; 
}
double Endereco::getLat() const{ 
    return lat; 
}
double Endereco::getLong() const{ 
    return longitude; 
}

// Criar endereço a partir de uma linha CSV
Endereco* Endereco::criarDeLinha(string linha) {
stringstream ss(linha);
string token;
string dados[10];
int i = 0;

// Separar por ;
while (getline(ss, token, ';') && i < 10) {
    dados[i++] = token;
}

// Verificar se leu todos os campos
if (i != 10) {
    return nullptr;
}

// Criar objeto Endereco
return new Endereco(
    dados[0],                    // idEnd
    stoi(dados[1]),              // idLog
    dados[2],                    // tipoLog
    dados[3],                    // log
    stoi(dados[4]),              // num
    dados[5],                    // bairro
    dados[6],                    // regiao
    dados[7],                    // cep
    stod(dados[8]),              // lat
    stod(dados[9])               // longitude
);
}

// Função para imprimir (debug)
void Endereco::imprimir() const {
cout << "IdEnd: " << idEnd << endl;
cout << "IdLog: " << idLog << endl;
cout << "TipoLog: " << tipoLog << endl;
cout << "Log: " << log << endl;
cout << "Num: " << num << endl;
cout << "Bairro: " << bairro << endl;
cout << "Regiao: " << regiao << endl;
cout << "CEP: " << cep << endl;
cout << "Lat: " << lat << endl;
cout << "Long: " << longitude << endl;
}