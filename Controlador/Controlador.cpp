#include "Controlador.h"
#include "../Validar/ValidarEntrada.h"
#include "../Vista/Vista.h"
#include "../Burbuja/Burbuja.h" // Incluido por si se usa la función en este archivo
#include <iostream>
#include <fstream> 
#include <sstream> 
#include <string>
#include <vector> 
#include <cstdlib> 
#include <direct.h>   
#include <sys/stat.h> 

ListaCircularDoble<Registro> *registrosGlobal = nullptr;

// Ruta donde se guardaran los archivos.
const std::string RUTA_DATA = "Data/"; 

// =========================================================================
// Funciones de Persistencia (Guardar y Cargar)
// =========================================================================

void crearDirectorio(const std::string& path) {
    // Usar _mkdir para compatibilidad con Windows, se puede cambiar a mkdir para POSIX
    _mkdir(path.c_str()); 
}


void guardarDatos(ListaCircularDoble<Registro> *registros, ListaCircularDoble<Persona> *personas) {
    crearDirectorio(RUTA_DATA);
    std::cout << "\nGuardando datos...\n";
    
    std::ofstream fileRegistros(RUTA_DATA + "data_registros.txt");
    if (registros && fileRegistros.is_open()) {
        registros->recorrer([&](Registro *r) {
            fileRegistros << r->fecha.getDia() << "/" << r->fecha.getMes() << "/" << r->fecha.getAnio() << " " << r->hora << "\n";
            r->asignaciones->recorrer([&](Asignacion *a) {
                fileRegistros << a->asientoNumero << "," << a->nombre << "," << a->cedula << "\n";
            });
            fileRegistros << "FIN_REGISTRO\n";
        });
        fileRegistros.close();
        std::cout << "Registros guardados.\n";
    }

    std::ofstream filePersonas(RUTA_DATA + "data_personas.txt");
    if (personas && filePersonas.is_open()) {
        personas->recorrer([&](Persona *p) {
            filePersonas << p->getNombre() << "," << p->getCedula() << "\n";
            p->getHistorial()->recorrer([&](Reserva *r) {
                filePersonas << r->getFecha().getDia() << "/" << r->getFecha().getMes() << "/" << r->getFecha().getAnio() << " " 
                             << r->getHora() << " " << r->getCantidad();
                int *asientos = r->getAsientos();
                for (int i = 0; i < r->getCantidad(); ++i) {
                    filePersonas << " " << asientos[i];
                }
                filePersonas << "\n";
            });
            filePersonas << "FIN_PERSONA\n";
        });
        filePersonas.close();
        std::cout << "Personas y sus historiales guardados.\n";
    }
}

void cargarDatos(ListaCircularDoble<Registro> *registros, ListaCircularDoble<Persona> *personas) {
    std::cout << "\nCargando datos...\n";
    std::string linea;
    
    std::ifstream fileRegistros(RUTA_DATA + "data_registros.txt");
    if (fileRegistros.is_open()) {
        Registro *registroActual = nullptr;
        while (std::getline(fileRegistros, linea)) {
            if (linea.empty()) continue;

            if (linea == "FIN_REGISTRO") {
                registroActual = nullptr;
                continue;
            }

            if (!registroActual) {
                std::stringstream ss(linea);
                std::string fechaStr;
                int dia, mes, anio, hora;
                
                ss >> fechaStr >> hora;
                
                size_t pos1 = fechaStr.find('/');
                size_t pos2 = fechaStr.find('/', pos1 + 1);
                int result;
                try {
                    dia = std::stoi(fechaStr.substr(0, pos1));
                    mes = std::stoi(fechaStr.substr(pos1 + 1, pos2 - pos1 - 1));
                    anio = std::stoi(fechaStr.substr(pos2 + 1));
                } catch (...) {
                    std::cerr << "Error de formato al cargar fecha de registro.\n";
                    continue;
                }

                Fecha f(dia, mes, anio);
                registroActual = new Registro(f, hora);
                registros->insertar(registroActual);
            } else {
                std::stringstream ss(linea);
                std::string segmento;
                std::vector<std::string> partes; 
                while(std::getline(ss, segmento, ',')) {
                    partes.push_back(segmento);
                }
                if (partes.size() == 3) {
                    int num = std::stoi(partes[0]);
                    registroActual->agregarAsignacion(num, partes[1], partes[2]);
                }
            }
        }
        fileRegistros.close();
        std::cout << "Registros cargados.\n";
    } else {
        std::cout << "Advertencia: Archivo data_registros.txt no encontrado. Se inicia sin registros previos.\n";
    }

    std::ifstream filePersonas(RUTA_DATA + "data_personas.txt");
    if (filePersonas.is_open()) {
        Persona *personaActual = nullptr;
        while (std::getline(filePersonas, linea)) {
            if (linea.empty()) continue;

            if (linea == "FIN_PERSONA") {
                personaActual = nullptr;
                continue;
            }

            if (!personaActual) {
                size_t coma = linea.find(',');
                std::string nombre = linea.substr(0, coma);
                std::string cedula = linea.substr(coma + 1);
                
                personaActual = new Persona(nombre, cedula);
                personas->insertar(personaActual);
            } else {
                std::stringstream ss(linea);
                std::string fechaStr, asientoStr;
                int hora, cantidad;
                
                ss >> fechaStr >> hora >> cantidad;
                
                size_t pos1 = fechaStr.find('/');
                size_t pos2 = fechaStr.find('/', pos1 + 1);
                int dia, mes, anio;
                try {
                    dia = std::stoi(fechaStr.substr(0, pos1));
                    mes = std::stoi(fechaStr.substr(pos1 + 1, pos2 - pos1 - 1));
                    anio = std::stoi(fechaStr.substr(pos2 + 1));
                } catch (...) {
                    std::cerr << "Error de formato al cargar fecha de reserva.\n";
                    continue;
                }
                
                Fecha f(dia, mes, anio);
                
                int *asientos = new int[cantidad];
                for (int i = 0; i < cantidad; ++i) {
                    ss >> asientos[i];
                }
                
                Reserva *r = new Reserva(f, hora, cantidad, asientos);
                personaActual->agregarReserva(r);
                delete[] asientos; 
            }
        }
        filePersonas.close();
        std::cout << "Personas y sus historiales cargados.\n";
    } else {
        std::cout << "Advertencia: Archivo data_personas.txt no encontrado. Se inicia sin historial de personas.\n";
    }
}

// =========================================================================
// Funciones del Controlador (Logica de Negocio)
// =========================================================================

Registro *buscarRegistro(const Fecha &f, int hora)
{
    if (!registrosGlobal) return nullptr;
    Registro *encontrado = nullptr;
    registrosGlobal->recorrer([&](Registro *r)
    {
        if (r->coincide(f, hora) && encontrado == nullptr)
            encontrado = r;
    });
    return encontrado;
}

Registro *obtenerRegistro(const Fecha &f, int hora)
{
    Registro *r = buscarRegistro(f, hora);
    if (r) return r;
    Registro *nuevo = new Registro(f, hora);
    registrosGlobal->insertar(nuevo);
    return nuevo;
}

void crearAsientosRec(ListaCircularDoble<Asiento> *lista, int actual, int maximo)
{
    if (actual > maximo) return;
    
    Asiento *a = new Asiento(actual);
    lista->insertar(a);
    crearAsientosRec(lista, actual + 1, maximo);
}

bool yaSeleccionado(int *seleccionados, int cantidadActual, int valor)
{
    for (int i = 0; i < cantidadActual; ++i)
        if (*(seleccionados + i) == valor) return true;
    return false;
}

bool esAsientoReservado(int asientoNumero, const Fecha &fecha, int hora) {
    Registro *r = buscarRegistro(fecha, hora);
    if (r) {
        return r->detalleAsignacion(asientoNumero) != nullptr;
    }
    return false;
}

/**
 * Implementacion: lee el dia solo para la reserva (restringido a 12-16 Nov 2025).
 */
void leerFechaReserva(int &dia, int &mes, int &anio) {
    mes = 11;
    anio = 2025;

    std::cout << "\nDias disponibles para reservar (Noviembre 2025):\n";
    std::cout << "12: Miercoles\n";
    std::cout << "13: Jueves\n";
    std::cout << "14: Viernes\n";
    std::cout << "15: Sabado\n";
    std::cout << "16: Domingo\n";

    while (true) {
        std::string diaStr = ValidarEntrada::leerSoloNumeros("Ingrese el numero de dia (12 al 16): ");
        int d;
        try { d = std::stoi(diaStr); } catch (...) { continue; }
        
        if (d < 12 || d > 16) { 
            std::cout << "Error: dia invalido. Debe ser un numero entre 12 y 16. Reiniciando...\n"; 
            continue; 
        }
        dia = d;
        break;
    }
}


/**
 * Proceso principal para realizar una reserva. (USA leerFechaReserva)
 */
void realizarReserva(Persona *persona, ListaCircularDoble<Asiento> *asientosGeneral, ListaCircularDoble<Asiento> *asientosVIP)
{
    int dia, mes, anio, hora, cantidad;
    
    std::cout << "\nIngrese la fecha de la reserva:\n";
    leerFechaReserva(dia, mes, anio); 
    
    do {
        std::string horaStr = ValidarEntrada::leerSoloNumeros(
            "Horas\n1. General 12:00 a 14:00\n2. General 15:00 a 17:00\n3. VIP 19:00 a 21:00\nElige la hora: ");
        hora = stoi(horaStr);
        if (hora < 1 || hora > 3) {
            std::cout << "Hora invalida. Elija 1, 2 o 3.\n";
        } else break;
    } while (true);

    int totalAsientos = (hora == 3) ? 12 : 20;
    Fecha f(dia, mes, anio); 
    ListaCircularDoble<Asiento> *listaElegida = (hora == 3) ? asientosVIP : asientosGeneral;

    mostrarEstadoAsientos(listaElegida, f, hora, false, registrosGlobal); 

    // --- LOGICA de DISPONIBILIDAD ---
    int disponibles = 0;
    // Lista temporal para almacenar los numeros de asientos disponibles
    std::vector<int> asientosDisponibles; 

    listaElegida->recorrer([&](Asiento *a) {
        if (!esAsientoReservado(a->getNumero(), f, hora)) {
            disponibles++;
            asientosDisponibles.push_back(a->getNumero());
        }
    });

    if (disponibles == 0) {
        std::cout << "No hay asientos disponibles para esta hora.\n";
        return;
    }
    std::cout << "Asientos disponibles: " << disponibles << " de " << totalAsientos << std::endl;

    // --- SOLICITUD DE CANTIDAD ---
    int attempts = 0;
    do {
        std::string cantStr = ValidarEntrada::leerSoloNumeros("Cantidad de asientos a reservar (max " + std::to_string(disponibles) + "): ");
        cantidad = stoi(cantStr);
        if (cantidad < 1 || cantidad > disponibles) {
            std::cout << "Cantidad invalida. Debe estar entre 1 y " << disponibles << ".\n";
            attempts++;
            if (attempts >= 5) {
                std::cout << "Error: demasiados intentos. Cancelando reserva.\n";
                return;
            }
        } else break;
    } while (true);

    // --- PROCESO DE SELECCION Y ASIGNACION ---
    int *seleccionados = new int[cantidad];
    
    if (cantidad == disponibles) {
        // REQUISITO CUMPLIDO: Si la cantidad es igual a los disponibles, asigna todos automaticamente.
        std::cout << "Asignando todos los " << disponibles << " asientos disponibles automaticamente.\n";
        for (int i = 0; i < cantidad; ++i) {
            seleccionados[i] = asientosDisponibles[i];
        }

    } else {
        // LOGICA DE INGRESO MANUAL
        std::cout << "Ingrese los " << cantidad << " asientos:\n";
        for (int i = 0; i < cantidad; ++i) {
            int num;
            while (true) {
                std::string numStr = ValidarEntrada::leerSoloNumeros("Asiento #" + std::to_string(i + 1) + " (1-" + std::to_string(totalAsientos) + "): ");
                num = stoi(numStr);
                
                if (num < 1 || num > totalAsientos) {
                    std::cout << "Error: numero invalido. Debe estar entre 1 y " << totalAsientos << ".\n";
                    continue;
                }
                if (yaSeleccionado(seleccionados, i, num)) {
                    std::cout << "Error: ya seleccionaste ese asiento antes. Elige otro.\n";
                    continue;
                }
                
                // Comprobar que el asiento no haya sido reservado por otro usuario (usando esAsientoReservado)
                if (esAsientoReservado(num, f, hora)) {
                    std::cout << "Error: ese asiento ya esta ocupado. Elige otro.\n";
                    continue;
                }
                
                break;
            }
            *(seleccionados + i) = num;
        }
    }


    Registro *reg = obtenerRegistro(f, hora); 
    int reservados = 0;

    for (int j = 0; j < cantidad; ++j) {
        int sel = *(seleccionados + j);
        
        // Comprobacion final
        if (!esAsientoReservado(sel, f, hora)) {
            reg->agregarAsignacion(sel, persona->getNombre(), persona->getCedula());
            reservados++;
        }
    }

    if (reservados > 0) {
        Reserva *r = new Reserva(f, hora, cantidad, seleccionados);
        persona->agregarReserva(r);
        std::cout << "Reserva de " << reservados << " asiento(s) registrada exitosamente para el dia " << dia << "/" << mes << "/" << anio << ".\n";
    } else {
        std::cout << "No se pudo reservar ningun asiento. Intente nuevamente.\n";
    }
    delete[] seleccionados;
}

/**
 * Permite al usuario buscar asientos por fecha y hora.
 */
void buscarPorFecha(ListaCircularDoble<Asiento> *asientosGeneral, ListaCircularDoble<Asiento> *asientosVIP)
{
    int dia, mes, anio, hora;
    std::cout << "\nIngrese la fecha a buscar (Dia/Mes/Anio):\n";
    ValidarEntrada::leerFecha(dia, mes, anio); 
    
    std::string horaStr;
    do {
        horaStr = ValidarEntrada::leerSoloNumeros("Horas\n1. General 12:00\n2. General 15:00\n3. VIP 19:00\nElige la hora: ");
        hora = stoi(horaStr);
        if (hora < 1 || hora > 3) {
            std::cout << "Hora invalida. Elija 1, 2 o 3.\n";
        } else break;
    } while (true);

    Fecha buscada(dia, mes, anio);
    ListaCircularDoble<Asiento> *listaElegida = (hora == 3) ? asientosVIP : asientosGeneral;
    
    std::cout << "\nResultados de la busqueda para el dia ";
    buscada.mostrar();
    std::cout << ".\n";
    mostrarEstadoAsientos(listaElegida, buscada, hora, true, registrosGlobal);
}

/**
 * Permite al usuario buscar el historial de reservas solo por CEDULA.
 */
void buscarPorPersona(ListaCircularDoble<Persona> *personas)
{
    std::string cedula;
    bool encontrado = false;
    bool cedulaValida = false;

    std::cout << "\nBusqueda por historial de reservas (solo cedula).\n";
    
    do {
        cedula = ValidarEntrada::leerSoloNumeros("Ingrese cedula a buscar: ");
        
        if (!ValidarEntrada::validarCedulaEcuatoriana(cedula)) {
            std::cout << "Error: cedula ingresada no es valida. Intente de nuevo.\n";
            cedulaValida = false;
        } else {
            cedulaValida = true;
        }
    } while (!cedulaValida);
    
    personas->recorrer([&](Persona *p)
    {
        if (p->getCedula() == cedula) 
        {
            p->mostrarHistorial();
            encontrado = true;
        }
    });
    
    if (!encontrado)
        std::cout << "Persona con cedula " << cedula << " no encontrada.\n";
        
}
