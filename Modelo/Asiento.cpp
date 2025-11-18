#include "Asiento.h"

Asiento::Asiento(int n) : numero(n), libre(true) {}

bool Asiento::estaLibre() const { return libre; }

void Asiento::ocupar() { libre = false; }

int Asiento::getNumero() const { return numero; }

void Asiento::mostrar() const {
    std::cout << "Asiento " << numero << " - " << (libre ? "Libre" : "Ocupado") << "\n";
}