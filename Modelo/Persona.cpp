#include "Persona.h"
#include <iostream>

Persona::Persona(const std::string &n, const std::string &c) : nombre(n), cedula(c) {
    historial = new ListaCircularDoble<Reserva>();
}

// Destructor para liberar la lista historial
Persona::~Persona() {
    delete historial;
}

std::string Persona::getCedula() const { return cedula; }
std::string Persona::getNombre() const { return nombre; }
ListaCircularDoble<Reserva> *Persona::getHistorial() const { return historial; }

void Persona::agregarReserva(Reserva *r) {
    historial->insertar(r);
}

void Persona::mostrarHistorial() const {
    std::cout << "Historial de " << nombre << " (" << cedula << "):\n";
    // La lista recorre y muestra cada reserva
    historial->recorrer([](Reserva *r) { r->mostrar(); });
}