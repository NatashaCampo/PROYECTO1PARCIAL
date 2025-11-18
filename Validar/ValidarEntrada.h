#ifndef VALIDARENTRADA_H
#define VALIDARENTRADA_H
#include <string>

class ValidarEntrada {
public:
    static std::string leerSoloLetras(const std::string &mensaje);
    static std::string leerSoloNumeros(const std::string &mensaje);
    static std::string leerCadena(const std::string &mensaje); 
    static bool validarCedulaEcuatoriana(const std::string &cedula);
    // Se mantiene la función original para permitir la búsqueda por cualquier fecha.
    static void leerFecha(int &dia, int &mes, int &anio); 
};
#endif