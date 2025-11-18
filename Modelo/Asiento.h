#pragma once
#include <iostream>

class Asiento {
private:
    int numero;
    bool libre;
public:
    Asiento(int n);
    bool estaLibre() const;
    void ocupar();
    int getNumero() const;
    void mostrar() const;
};