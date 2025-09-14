#include "arvore_residuos.hpp"

void inicializar(arvore *a) {
    a->raiz = NULL;
}

void inserir(arvore *a, Residuo r) {
    no_arvore *novo = new no_arvore;
    novo->residuo = r;
    novo->esq = NULL;
    novo->dir = NULL;
    
    if (a->raiz == NULL) {
        a->raiz = novo;
    } else {
        no_arvore *atual = a->raiz;
        no_arvore *pai = NULL;
        
        while (atual != NULL) {
            pai = atual;
            if (r.tipo < atual->residuo.tipo) {
                atual = atual->esq;
            } else {
                atual = atual->dir;
            }
        }
        
        if (r.tipo < pai->residuo.tipo) {
            pai->esq = novo;
        } else {
            pai->dir = novo;
        }
    }
}

void imprimirEmOrdem(no_arvore *no) {
    if (no != NULL) {
        imprimirEmOrdem(no->esq);
        std::cout << "Tipo: " << no->residuo.tipo << ", Peso: " << no->residuo.peso << std::endl;
        imprimirEmOrdem(no->dir);
    }
}

void imprimir(arvore *a) {
    if (a->raiz == NULL) {
        std::cout << "Arvore vazia\n";
        return;
    }
    std::cout << "Arvore (em ordem):\n";
    imprimirEmOrdem(a->raiz);
}