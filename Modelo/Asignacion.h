#pragma once
#include <string>

class Asignacion {
public:
    int asientoNumero;
    std::string nombre;
    std::string cedula;
    Asignacion(int n, const std::string &nom, const std::string &ced);
};