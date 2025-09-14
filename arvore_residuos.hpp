#ifndef ARVORE_RESIDUOS_HPP
#define ARVORE_RESIDUOS_HPP

#include "Residuo.hpp"
#include <iostream>

struct no_arvore {
    Residuo residuo;
    no_arvore *esq;
    no_arvore *dir;
};

struct arvore {
    no_arvore *raiz;
};

void inicializar(arvore *a);
void inserir(arvore *a, Residuo r);
void imprimir(arvore *a);
void imprimirEmOrdem(no_arvore *no);

#endif