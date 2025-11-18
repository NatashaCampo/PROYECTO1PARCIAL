#pragma once
#include "../Modelo/Persona.h"
#include "../Modelo/ListaCircularDoble.h"
#include "../Modelo/Asiento.h"
#include "../Modelo/Registro.h"
#include "../Modelo/Asignacion.h"
#include "../Modelo/Fecha.h"


extern ListaCircularDoble<Registro> *registrosGlobal;

// --- Funciones de Persistencia (NUEVO) ---
void guardarDatos(ListaCircularDoble<Registro> *registros, ListaCircularDoble<Persona> *personas);
void cargarDatos(ListaCircularDoble<Registro> *registros, ListaCircularDoble<Persona> *personas);
// ------------------------------------------

Registro *buscarRegistro(const Fecha &f, int hora);
Registro *obtenerRegistro(const Fecha &f, int hora);
void crearAsientosRec(ListaCircularDoble<Asiento> *lista, int actual, int maximo);
bool esAsientoReservado(int asientoNumero, const Fecha &fecha, int hora);
bool yaSeleccionado(int *seleccionados, int cantidadActual, int valor);

void leerFechaReserva(int &dia, int &mes, int &anio); 

void realizarReserva(Persona *persona, ListaCircularDoble<Asiento> *asientosGeneral, ListaCircularDoble<Asiento> *asientosVIP);
void buscarPorFecha(ListaCircularDoble<Asiento> *asientosGeneral, ListaCircularDoble<Asiento> *asientosVIP);
void buscarPorPersona(ListaCircularDoble<Persona> *personas);