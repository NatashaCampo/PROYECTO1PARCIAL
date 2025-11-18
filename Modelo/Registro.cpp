#include "Registro.h"
#include <functional> 

Registro::Registro(const Fecha &f, int h) : fecha(f), hora(h) {
    asignaciones = new ListaCircularDoble<Asignacion>();
}

Registro::~Registro() {
    // Libera la memoria de la lista de asignaciones
    delete asignaciones;
}

bool Registro::coincide(const Fecha &f, int h) const {
    return fecha.esIgual(f) && hora == h;
}

Asignacion *Registro::buscarAsignacion(int numero) {
    Asignacion *encontrado = nullptr;
    asignaciones->recorrer([&](Asignacion *a) {
        if (a->asientoNumero == numero && !encontrado) {
            encontrado = a;
        }
    });
    return encontrado;
}

void Registro::agregarAsignacion(int numero, const std::string &nom, const std::string &ced) {
    Asignacion *a = buscarAsignacion(numero);
    if (!a) {
        Asignacion *n = new Asignacion(numero, nom, ced);
        asignaciones->insertar(n);
    }
}

Asignacion *Registro::detalleAsignacion(int numero) {
    return buscarAsignacion(numero);
}