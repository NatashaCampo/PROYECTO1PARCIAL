#pragma once
#include <iostream>

class Fecha {
private:
    int dia, mes, anio;
public:
    Fecha(int d = 0, int m = 0, int a = 0);
    bool esIgual(const Fecha &otra) const;
    void mostrar() const;
    bool operator<(const Fecha &otra) const;
    // Getters para persistencia
    int getDia() const { return dia; }
    int getMes() const { return mes; }
    int getAnio() const { return anio; }
};