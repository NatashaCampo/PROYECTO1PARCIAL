#pragma once
#include "../Modelo/ListaCircularDoble.h"
#include <utility> // Para std::swap

/**
 * @brief Ordena una ListaCircularDoble utilizando el algoritmo de la Burbuja.
 * * Se ha generalizado el argumento de comparación (Comp) para aceptar lambdas,
 * functors o punteros a función, resolviendo el error de compilación.
 * * @tparam T Tipo de datos almacenados en la lista (punteros).
 * @tparam Comp Tipo del objeto de comparación (lambda/functor/puntero a función).
 * @param lista Puntero a la lista a ordenar.
 * @param cmp Objeto invocable para comparar dos elementos: debe retornar true si 'a' es mayor que 'b'.
 */
template<typename T, typename Comp> 
void ordenarBurbuja(ListaCircularDoble<T> *lista, Comp cmp) {
    if (!lista || !lista->getCabeza() || lista->getCabeza()->siguiente == lista->getCabeza()) return; // Agregada verificación de lista vacía/un solo elemento
    
    // El código de la plantilla debe estar en el archivo de encabezado para su correcta instanciación.
    bool ordenado;
    do {
        ordenado = true;
        
        Nodo<T> *cabeza = lista->getCabeza();
        Nodo<T> *ultimo = cabeza->anterior; 

        Nodo<T> *actual = cabeza;
        
        // Iteramos para comparar los elementos en la lista circular
        do {
            Nodo<T> *siguiente = actual->siguiente;
            
            // Si el elemento actual es "mayor" que el siguiente (según el criterio cmp)
            if (cmp(actual->valor, siguiente->valor)) {
                // Swapear los punteros a los datos (T*) dentro de los nodos.
                std::swap(actual->valor, siguiente->valor); 
                ordenado = false;
            }
            actual = siguiente;
            
            // Condición de parada para evitar bucle infinito en listas circulares:
            // Paramos cuando la cabeza de la lista se haya movido una vuelta completa,
            // o si el siguiente nodo es la nueva cabeza (si la lista no tiene tamaño).
            // Simplificamos la lógica basándonos en el nodo 'ultimo' original.
            if (actual->siguiente == cabeza) break;

        } while (actual != ultimo); 
        
    } while (!ordenado);
}