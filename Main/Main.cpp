#include "../Controlador/Controlador.h"
#include "../Vista/Vista.h"
#include "../Validar/ValidarEntrada.h"
#include "../Modelo/Fecha.h"
#include "../Modelo/Persona.h" 
#include "../Burbuja/Burbuja.h" // Se incluye la definición de la plantilla
#include <iostream>
#include <string>
#include <algorithm> 
#include <cctype>

// Declaraciones externas necesarias
extern ListaCircularDoble<Registro> *registrosGlobal;
extern void crearAsientosRec(ListaCircularDoble<Asiento> *lista, int actual, int maximo);

// Funcion auxiliar para normalizar nombres
std::string toLower(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

int main()
{
    // Inicializacion de listas
    registrosGlobal = new ListaCircularDoble<Registro>(); 
    ListaCircularDoble<Persona> *personas = new ListaCircularDoble<Persona>();
    ListaCircularDoble<Asiento> *asientosGeneral = new ListaCircularDoble<Asiento>();
    ListaCircularDoble<Asiento> *asientosVIP = new ListaCircularDoble<Asiento>();

    // Creación de asientos de forma recursiva
    crearAsientosRec(asientosGeneral, 1, 20);
    crearAsientosRec(asientosVIP, 1, 12);
    
    // *** Cargar datos al inicio ***
    cargarDatos(registrosGlobal, personas);

    while (true)
    {
        std::cout << "\n=== menu ===\n";
        std::cout << "1. Reservar\n";
        std::cout << "2. Buscar\n";
        std::cout << "3. Ordenamiento por Burbuja (Personas por Nombre Z-A)\n"; // Título más descriptivo
        std::cout << "4. Salir\n";
        std::cout << "Seleccione una opcion: ";

        std::string opcionStr = ValidarEntrada::leerSoloNumeros("");
        int opcion = 0;
        try {
            opcion = std::stoi(opcionStr);
        } catch (...) {
            std::cout << "Error en la entrada. Intente de nuevo.\n";
            continue;
        }

        switch (opcion)
        {
        case 1:
        {
            std::string nombre = ValidarEntrada::leerSoloLetras("Nombre: ");
            std::string cedula;
            
            do
            {
                cedula = ValidarEntrada::leerSoloNumeros("Cedula: ");
                if (!ValidarEntrada::validarCedulaEcuatoriana(cedula))
                {
                    std::cout << "Cedula invalida. Intente nuevamente.\n";
                }
            } while (!ValidarEntrada::validarCedulaEcuatoriana(cedula));
            
            Persona *persona = nullptr;
            personas->recorrer([&](Persona *p)
            {
                if (p->getCedula() == cedula)
                    persona = p;
            });
            
            if (persona)
            {
                // Regla critica: Cedula existente debe coincidir con el nombre
                if (toLower(persona->getNombre()) != toLower(nombre)) {
                    std::cout << "Error de identidad. \n";
                    std::cout << "La cedula " << cedula << " ya esta registrada bajo el nombre de " << persona->getNombre() << ".\n";
                    std::cout << "No se puede usar un nombre diferente. Corrija el nombre o la cedula.\n";
                    break; // Regresar al menu principal
                }
                std::cout << "Sesion reanudada como: " << persona->getNombre() << ".\n";
            }
            else
            {
                // Nuevo registro
                persona = new Persona(nombre, cedula);
                personas->insertar(persona);
                std::cout << "Persona registrada y sesion iniciada.\n";
            }
            
            realizarReserva(persona, asientosGeneral, asientosVIP);
            break;
        }
        case 2:
        {
            std::cout << "Buscar por:\n";
            std::cout << "1. Fecha (Lista de asientos)\n";
            std::cout << "2. Persona (Historial de reservas por cedula)\n"; 
            std::cout << "Seleccione: ";
            std::string tipoStr = ValidarEntrada::leerSoloNumeros("");
            int tipo = stoi(tipoStr);
            if (tipo == 1)
                buscarPorFecha(asientosGeneral, asientosVIP);
            else if (tipo == 2)
                buscarPorPersona(personas);
            else
                std::cout << "Opcion no valida para busqueda.\n";
            break;
        }
        case 3:
        {
            std::cout << "Ordenando la lista de Personas por Nombre (descendente Z-A) con Burbuja...\n";
            ordenarBurbuja(personas, [](Persona *a, Persona *b) {
                // Orden descendente (Z-A): true si 'a' es mayor que 'b'
                return a->getNombre() > b->getNombre(); 
            });
            
            std::cout << "Lista de Personas ordenada exitosamente. Contenido:\n";
            std::cout << "------------------------------------------\n";
            
            // Recorrer y mostrar la lista de Personas ordenada
            personas->recorrer([&](Persona *p) {
                std::cout << "Nombre: " << p->getNombre() << " | Cedula: " << p->getCedula() << "\n";
            });
            
            std::cout << "------------------------------------------\n";
            break;
        }
                
        case 4:
            guardarDatos(registrosGlobal, personas);
            // liberar memoria igual
            return 0;
        default:
            std::cout << "Opcion no valida.\n";
        }
    }
}