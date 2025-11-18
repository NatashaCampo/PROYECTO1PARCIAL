#include "Fecha.h"

Fecha::Fecha(int d, int m, int a) : dia(d), mes(m), anio(a) {}

bool Fecha::esIgual(const Fecha &otra) const {
    return dia == otra.dia && mes == otra.mes && anio == otra.anio;
}

void Fecha::mostrar() const {
    std::cout << dia << "/" << mes << "/" << anio;
}

bool Fecha::operator<(const Fecha &otra) const {
    if (anio != otra.anio) return anio < otra.anio;
    if (mes != otra.mes) return mes < otra.mes;
    return dia < otra.dia;
}