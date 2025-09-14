#ifndef RESIDUO_HPP
#define RESIDUO_HPP

struct Residuo {
    enum Tipo { ORGANICO, RECICLAVEL, REJEITO };
    Tipo tipo;
    float peso;
};

#endif