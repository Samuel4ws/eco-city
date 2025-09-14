#ifndef FILA_RESIDUOS_HPP
#define FILA_RESIDUOS_HPP

#include "Residuo.hpp"

struct no_fila {
    Residuo residuo;
    no_fila *prox;
};

struct Fila {
    no_fila *inicio;
    no_fila *fim;
};

void inicializar(Fila *f);
void enfileirar(Fila *f, Residuo r);
void imprimir(Fila *f);
int remover(Fila *f, Residuo &r);
int calcularOcupacao(Fila *f);

#endif