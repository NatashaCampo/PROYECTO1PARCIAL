#pragma once
template <typename T>
class Nodo {
public:
    T *valor;
    Nodo<T> *siguiente;
    Nodo<T> *anterior;
    Nodo(T *val) : valor(val), siguiente(nullptr), anterior(nullptr) {}
};

