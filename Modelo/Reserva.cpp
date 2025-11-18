#include "Reserva.h"
#include <iostream>

Reserva::Reserva(Fecha f, int h, int c, int *lista)
    : fecha(f), hora(h), cantidad(c) {
    // Usando malloc/free (estilo C)
    asientos = (int *)malloc(c * sizeof(int));
    if (!asientos) {
        std::cout << "Error al asignar memoria para los asientos.\n";
        exit(1);
    }
    asignarAsientosRec(lista, 0);
}

Reserva::~Reserva() {
    // Liberar memoria asignada con malloc
    free(asientos);
}

void Reserva::asignarAsientosRec(int *lista, int index) {
    if (index == cantidad) return;
    // Uso de aritmetica de punteros
    *(asientos + index) = *(lista + index);
    asignarAsientosRec(lista, index + 1);
}

Fecha Reserva::getFecha() const { return fecha; }
int Reserva::getHora() const { return hora; }
int Reserva::getCantidad() const { return cantidad; }
int *Reserva::getAsientos() const { return asientos; }

void Reserva::mostrar() const {
    std::cout << "Reserva en ";
    fecha.mostrar();
    std::cout << " - Hora " << hora << " - Asientos: ";
    mostrarAsientosRec(0);
    std::cout << "\n";
}

void Reserva::mostrarAsientosRec(int index) const {
    if (index == cantidad) return;
    std::cout << *(asientos + index) << " ";
    mostrarAsientosRec(index + 1);
}

bool Reserva::coincide(const Fecha &f, int h) const {
    return fecha.esIgual(f) && hora == h;
}