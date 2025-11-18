#include "ValidarEntrada.h"
#include <iostream>
#include <cctype>
#include <string>
#include <sstream>

using namespace std;

static bool esBisiesto(int anio) {
    if (anio % 400 == 0) return true;
    if (anio % 100 == 0) return false;
    return (anio % 4 == 0);
}

// *** FUNCION MODIFICADA ***
std::string ValidarEntrada::leerSoloLetras(const std::string &mensaje) {
    string input;
    bool valido;
    const int MAX_CARACTERES = 25; // Definimos el limite

    do {
        valido = true;
        cout << mensaje;
        getline(cin, input);
        
        // Limpieza de espacios al inicio y al final
        input.erase(0, input.find_first_not_of(" \t\n\r"));
        input.erase(input.find_last_not_of(" \t\n\r") + 1);
        
        // 1. Validacion de contenido (solo letras y espacios)
        for (char c : input) {
            if (!isalpha(c) && c != ' ') { valido = false; break; }
        }
        
        // 2. Validacion de longitud
        if (valido && input.length() > MAX_CARACTERES) {
            valido = false;
        }

        if (!valido || input.empty()) {
            cout << "Error: solo letras y espacios (no vacio). ";
            if (input.length() > MAX_CARACTERES) {
                cout << "El nombre no debe exceder los " << MAX_CARACTERES << " caracteres.\n";
            } else {
                cout << "\n";
            }
        }
    } while (!valido || input.empty());
    
    return input;
}
// *** FIN FUNCION MODIFICADA ***

std::string ValidarEntrada::leerSoloNumeros(const std::string &mensaje) {
    string input;
    bool valido;
    do {
        valido = true;
        cout << mensaje;
        getline(cin, input);

        input.erase(0, input.find_first_not_of(" \t\n\r"));
        input.erase(input.find_last_not_of(" \t\n\r") + 1);
        
        for (char c : input) {
            if (!isdigit(c)) { valido = false; break; }
        }
        if (!valido || input.empty()) cout << "Error: solo numeros (no vacio).\n";
    } while (!valido || input.empty());
    return input;
}

std::string ValidarEntrada::leerCadena(const std::string &mensaje) {
    string input;
    do {
        cout << mensaje;
        getline(cin, input);
        input.erase(0, input.find_first_not_of(" \t\n\r"));
        input.erase(input.find_last_not_of(" \t\n\r") + 1);
        
        if (input.empty()) {
            cout << "Error: la entrada no puede estar vacia.\n";
        }
    } while (input.empty());
    return input;
}

bool ValidarEntrada::validarCedulaEcuatoriana(const std::string &cedula) {
    if (cedula.length() != 10) return false;

    for (char c : cedula) if (!isdigit(c)) return false;

    int provincia = (cedula[0] - '0') * 10 + (cedula[1] - '0');
    if (provincia < 1 || provincia > 24) return false;

    int tercer = cedula[2]-'0';
    if (tercer >= 6) return false;

    int suma = 0;
    for (int i = 0; i < 9; ++i) {
        int num = cedula[i]-'0';
        if (i%2==0) { 
            num *= 2; 
            if (num > 9) num -= 9; 
        }
        suma += num;
    }

    int resultado = (10 - (suma % 10)) % 10;
    return resultado == (cedula[9]-'0');
}

/**
 * Funcion original: pide dia, mes y anio, validando el rango de anios 2025-2028.
 * (Usada solo para la busqueda por fecha).
 */
void ValidarEntrada::leerFecha(int &dia, int &mes, int &anio) {
    while (true) {
        string diaStr = leerSoloNumeros("Dia: ");
        dia = stoi(diaStr);

        string mesStr = leerSoloNumeros("Mes: ");
        mes = stoi(mesStr);
        
        string anioStr = leerSoloNumeros("Anio: ");
        anio = stoi(anioStr);

        if (anio < 2025 || anio > 2028) { 
            cout << "Error: anio invalido. Debe estar entre 2025 y 2028. Reiniciando...\n"; 
            continue; 
        }
        
        if (mes < 1 || mes > 12) { 
            cout << "Error: mes invalido. Debe estar entre 1 y 12. Reiniciando...\n"; 
            continue; 
        }

        bool valido = true;
        
        if (dia < 1 || dia > 31) valido = false;
        else if (mes == 2) {
            int maxFeb = esBisiesto(anio) ? 29 : 28;
            if (dia > maxFeb) valido = false;
        } else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
            if (dia > 30) valido = false;
        }
        
        if (!valido) {
            cout << "Error: fecha invalida para el mes/anio (" << dia << "/" << mes << "/" << anio << "). Reiniciando...\n";
            continue;
        }
        
        break;
    }
}