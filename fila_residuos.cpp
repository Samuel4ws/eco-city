#include "fila_residuos.hpp"
#include <iostream>

void inicializar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void enfileirar(Fila *f, Residuo r) {
    no_fila *novo = new no_fila;
    novo->residuo = r;
    novo->prox = NULL;
    if (f->inicio == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

void imprimir(Fila *f) {
    if (f->inicio == NULL) {
        std::cout << "Fila vazia\n";
        return;
    }
    no_fila *atual = f->inicio;
    while (atual != NULL) {
        std::cout << "Tipo: " << atual->residuo.tipo << ", Peso: " << atual->residuo.peso << "\n";
        atual = atual->prox;
    }
}

int remover(Fila *f, Residuo &r) {
    if (f->inicio == NULL) return 0;
    no_fila *temp = f->inicio;
    r = temp->residuo;
    f->inicio = f->inicio->prox;
    if (f->inicio == NULL) f->fim = NULL;
    delete temp;
    return 1;
}

int calcularOcupacao(Fila *f) {
    int cont = 0;
    no_fila *atual = f->inicio;
    while (atual != NULL) {
        cont++;
        atual = atual->prox;
    }
    return cont;
}