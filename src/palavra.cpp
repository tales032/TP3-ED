#include "palavra.h"
#include <iostream>
#include <algorithm>


IndicePalavras::IndicePalavras() : raiz(nullptr) {
}

IndicePalavras::~IndicePalavras() {
destruirArvore(raiz);
}

void IndicePalavras::destruirArvore(NoAVL* no) {
if (no == nullptr) return;

destruirArvore(no->esquerda);
destruirArvore(no->direita);

// Liberar lista de IdLog
NoIdLog* atual = no->listaIdLog;
while (atual != nullptr) {
    NoIdLog* proximo = atual->proximo;
    delete atual;
    atual = proximo;
}

delete no;
}

int IndicePalavras::obterAltura(NoAVL* no) {
if (no == nullptr) return 0;
return no->altura;
}

int IndicePalavras::obterBalanceamento(NoAVL* no) {
if (no == nullptr) return 0;
return obterAltura(no->esquerda) - obterAltura(no->direita);
}

// Rotação à direita
NoAVL* IndicePalavras::rotacaoDireita(NoAVL* y) {
NoAVL* x = y->esquerda;
NoAVL* T2 = x->direita;

// Realizar rotação
x->direita = y;
y->esquerda = T2;

// Atualizar alturas
y->altura = max(obterAltura(y->esquerda), obterAltura(y->direita)) + 1;
x->altura = max(obterAltura(x->esquerda), obterAltura(x->direita)) + 1;

return x;
}

// Rotação à esquerda
NoAVL* IndicePalavras::rotacaoEsquerda(NoAVL* x) {
NoAVL* y = x->direita;
NoAVL* T2 = y->esquerda;

// Realizar rotação
y->esquerda = x;
x->direita = T2;

// Atualizar alturas
x->altura = max(obterAltura(x->esquerda), obterAltura(x->direita)) + 1;
y->altura = max(obterAltura(y->esquerda), obterAltura(y->direita)) + 1;

return y;
}

// ==================== INSERÇÃO ====================

void IndicePalavras::inserir(string palavra, int idLog) {
raiz = inserirNo(raiz, palavra, idLog);
}

NoAVL* IndicePalavras::inserirNo(NoAVL* no, string palavra, int idLog) {
// 1. Inserção BST normal
if (no == nullptr) {
    NoAVL* novoNo = new NoAVL(palavra);
    adicionarIdLogNaLista(novoNo->listaIdLog, idLog);
    return novoNo;
}

if (palavra < no->palavra) {
    no->esquerda = inserirNo(no->esquerda, palavra, idLog);
} else if (palavra > no->palavra) {
    no->direita = inserirNo(no->direita, palavra, idLog);
} else {
    // Palavra já existe, apenas adicionar idLog na lista
    adicionarIdLogNaLista(no->listaIdLog, idLog);
    return no;
}

// 2. Atualizar altura
no->altura = 1 + max(obterAltura(no->esquerda), obterAltura(no->direita));

// 3. Obter fator de balanceamento
int balanceamento = obterBalanceamento(no);

// 4. Balancear se necessário

// Caso Esquerda-Esquerda
if (balanceamento > 1 && palavra < no->esquerda->palavra) {
    return rotacaoDireita(no);
}

// Caso Direita-Direita
if (balanceamento < -1 && palavra > no->direita->palavra) {
    return rotacaoEsquerda(no);
}

// Caso Esquerda-Direita
if (balanceamento > 1 && palavra > no->esquerda->palavra) {
    no->esquerda = rotacaoEsquerda(no->esquerda);
    return rotacaoDireita(no);
}

// Caso Direita-Esquerda
if (balanceamento < -1 && palavra < no->direita->palavra) {
    no->direita = rotacaoDireita(no->direita);
    return rotacaoEsquerda(no);
}

return no;
}

// Adicionar idLog na lista (evita duplicatas)
void IndicePalavras::adicionarIdLogNaLista(NoIdLog*& lista, int idLog) {
// Verificar se já existe
NoIdLog* atual = lista;
while (atual != nullptr) {
    if (atual->idLog == idLog) {
        return;  // Já existe, não adicionar
    }
    atual = atual->proximo;
}

// Adicionar no início
NoIdLog* novoNo = new NoIdLog(idLog);
novoNo->proximo = lista;
lista = novoNo;
}


NoIdLog* IndicePalavras::buscar(string palavra) {
NoAVL* no = buscarNo(raiz, palavra);
if (no == nullptr) {
    return nullptr;
}
return no->listaIdLog;
}

NoAVL* IndicePalavras::buscarNo(NoAVL* no, string palavra) {
if (no == nullptr) {
    return nullptr;
}

if (palavra == no->palavra) {
    return no;
} else if (palavra < no->palavra) {
    return buscarNo(no->esquerda, palavra);
} else {
    return buscarNo(no->direita, palavra);
}
}


void IndicePalavras::imprimir() const {
cout << "=== ÍNDICE DE PALAVRAS ===" << endl;
imprimirEmOrdem(raiz);
}

void IndicePalavras::imprimirEmOrdem(NoAVL* no) const {
if (no == nullptr) return;

imprimirEmOrdem(no->esquerda);

cout << "Palavra: " << no->palavra << " -> IdLogs: ";
NoIdLog* atual = no->listaIdLog;
while (atual != nullptr) {
    cout << atual->idLog;
    if (atual->proximo != nullptr) cout << ", ";
    atual = atual->proximo;
}
cout << endl;

imprimirEmOrdem(no->direita);
}