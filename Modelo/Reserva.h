#pragma once
#include "Fecha.h"
#include <iostream>
#include <cstdlib> 

class Reserva {
private:
    Fecha fecha;
    int hora;
    int cantidad;
    int *asientos;
public:
    Reserva(Fecha f, int h, int c, int *lista);
    ~Reserva();
    void asignarAsientosRec(int *lista, int index);
    Fecha getFecha() const;
    int getHora() const;
    int getCantidad() const;
    int *getAsientos() const; // Devuelve el puntero al array de asientos
    void mostrar() const;
    void mostrarAsientosRec(int index) const;
    bool coincide(const Fecha &f, int h) const;
};