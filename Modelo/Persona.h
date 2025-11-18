#pragma once
#include <string>
#include "Reserva.h"
#include "ListaCircularDoble.h"

class Persona {
private:
    std::string nombre;
    std::string cedula;
    ListaCircularDoble<Reserva> *historial;
public:
    Persona(const std::string &n, const std::string &c);
    ~Persona();
    std::string getCedula() const;
    std::string getNombre() const;
    ListaCircularDoble<Reserva> *getHistorial() const;
    void agregarReserva(Reserva *r);
    void mostrarHistorial() const;
};