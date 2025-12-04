#ifndef PALAVRA_H
#define PALAVRA_H

#include <string>
using namespace std;

// Nó da lista de IdLog (logradouros que contêm a palavra)
struct NoIdLog {
int idLog;
NoIdLog* proximo;

NoIdLog(int id) : idLog(id), proximo(nullptr) {}
};

// Nó da Árvore AVL
struct NoAVL {
string palavra;
NoIdLog* listaIdLog;  // Lista de logradouros com essa palavra
int altura;
NoAVL* esquerda;
NoAVL* direita;

NoAVL(string p) : palavra(p), listaIdLog(nullptr), altura(1), 
                  esquerda(nullptr), direita(nullptr) {}
};

class IndicePalavras {
private:
NoAVL* raiz;

// Funções auxiliares da AVL
int obterAltura(NoAVL* no);
int obterBalanceamento(NoAVL* no);
NoAVL* rotacaoDireita(NoAVL* y);
NoAVL* rotacaoEsquerda(NoAVL* x);
NoAVL* inserirNo(NoAVL* no, string palavra, int idLog);
NoAVL* buscarNo(NoAVL* no, string palavra);
void destruirArvore(NoAVL* no);
void imprimirEmOrdem(NoAVL* no) const;

// Adicionar idLog na lista (evita duplicatas)
void adicionarIdLogNaLista(NoIdLog*& lista, int idLog);

public:
// Construtor e Destrutor
IndicePalavras();
~IndicePalavras();

// Inserir palavra e associar com idLog
void inserir(string palavra, int idLog);

// Buscar palavra e retornar lista de idLog
NoIdLog* buscar(string palavra);

// Debug
void imprimir() const;
};

#endif