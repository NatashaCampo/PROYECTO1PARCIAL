#pragma once
#include "Fecha.h"
#include "ListaCircularDoble.h"
#include "Asignacion.h"
#include <string> 

class Registro {
public:
    Fecha fecha;
    int hora;
    ListaCircularDoble<Asignacion> *asignaciones;
    Registro(const Fecha &f, int h);
    ~Registro();
    bool coincide(const Fecha &f, int h) const;
    Asignacion *buscarAsignacion(int numero);
    void agregarAsignacion(int numero, const std::string &nom, const std::string &ced); 
    Asignacion *detalleAsignacion(int numero);
};