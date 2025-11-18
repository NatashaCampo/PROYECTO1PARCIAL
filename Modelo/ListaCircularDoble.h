#pragma once
#include <functional>
#include <iostream>
#include "Nodo.h"

template <typename T>
class ListaCircularDoble {
private:
    Nodo<T> *cabeza;
    void recorrerRecursivo(Nodo<T> *actual, Nodo<T> *inicio, const std::function<void(T*)> &accion, bool primera) {
        if (!actual) return;
        if (!primera && actual == inicio) return;
        accion(actual->valor);
        recorrerRecursivo(actual->siguiente, inicio, accion, false);
    }
    void insertarRecursivo(Nodo<T> *nuevo, Nodo<T> *actual) {
        if (actual->siguiente == cabeza) {
            actual->siguiente = nuevo;
            nuevo->anterior = actual;
            nuevo->siguiente = cabeza;
            cabeza->anterior = nuevo;
            return;
        }
        insertarRecursivo(nuevo, actual->siguiente);
    }
public:
    ListaCircularDoble() : cabeza(nullptr) {}
    
    // Destructor para liberar toda la memoria de los nodos y los objetos T*
    ~ListaCircularDoble() {
        if (!cabeza) return;
        Nodo<T> *actual = cabeza->siguiente;
        while (actual != cabeza) {
            Nodo<T> *temp = actual;
            actual = actual->siguiente;
            delete temp->valor; // Liberar el objeto T*
            delete temp;
        }
        delete cabeza->valor;
        delete cabeza;
        cabeza = nullptr;
    }

    void insertar(T *val) {
        Nodo<T> *nuevo = new Nodo<T>(val);
        if (!nuevo) {
            std::cout << "Error: no se pudo reservar memoria.\n";
            return;
        }
        if (!cabeza) {
            nuevo->siguiente = nuevo; nuevo->anterior = nuevo; cabeza = nuevo;
            return;
        }
        insertarRecursivo(nuevo, cabeza);
    }
    Nodo<T> *getCabeza() const { return cabeza; }
    void recorrer(std::function<void(T *)> accion) {
        if (!cabeza) return;
        recorrerRecursivo(cabeza, cabeza, accion, true);
    }
};