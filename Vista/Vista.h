#pragma once
#include "../Modelo/Fecha.h"
#include "../Modelo/ListaCircularDoble.h"
#include "../Modelo/Registro.h"
#include "../Modelo/Asignacion.h"
#include "../Modelo/Asiento.h"
#include <iostream>
#include <string>

inline void mostrarAsientoEstado(int numero, const Fecha &fecha, int hora, bool mostrarDetalle, ListaCircularDoble<Registro> *registrosGlobal)
{
    Registro *r = nullptr;
    r = nullptr;
    if (registrosGlobal)
    {
        registrosGlobal->recorrer([&](Registro *reg)
        {
            if (reg->coincide(fecha, hora))
                r = reg;
        });
    }
    if (r)
    {
        Asignacion *a = r->detalleAsignacion(numero);
        if (a)
        {
            if (mostrarDetalle)
                std::cout << "Asiento " << numero << " - " << a->nombre << " (" << a->cedula << ")\n";
            else
                std::cout << "Asiento " << numero << " - Ocupado\n";
            return;
        }
    }
    std::cout << "Asiento " << numero << " - Libre\n";
}

inline void mostrarEstadoAsientos(ListaCircularDoble<Asiento> *asientos, const Fecha &fecha, int hora, bool mostrarDetalle, ListaCircularDoble<Registro> *registrosGlobal)
{
    std::cout << "--- Estado de todos los asientos para ";
    fecha.mostrar();
    std::cout << " hora " << hora << " ---\n";
    asientos->recorrer([&](Asiento *a)
    {
        mostrarAsientoEstado(a->getNumero(), fecha, hora, mostrarDetalle, registrosGlobal);
    });
}
