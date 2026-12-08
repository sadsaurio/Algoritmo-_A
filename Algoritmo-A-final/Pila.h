#pragma once

// Estructura LIFO utilizada para reconstruir la traza de solucion paso a paso en A*
template <typename T>
class Pila {
private:
    struct Nodo {
        T dato;
        Nodo* abajo;
        Nodo(const T& d, Nodo* a) : dato(d), abajo(a) {}
    };
    Nodo* cima;
    int cant;

public:
    Pila() : cima(nullptr), cant(0) {}
    ~Pila() { vaciar(); }
    Pila(const Pila&) = delete;
    Pila& operator=(const Pila&) = delete;

    // Inserta un elemento en la cima de la pila
    void apilar(const T& elemento) {
        cima = new Nodo(elemento, cima);
        cant++;
    }

    // Extrae el elemento superior de la pila
    bool desapilar(T& salida) {
        if (cima == nullptr) return false;
        Nodo* temporal = cima;
        salida = temporal->dato;
        cima = cima->abajo;
        delete temporal;
        cant--;
        return true;
    }

    bool estaVacia() const { return cima == nullptr; }
    int tamano() const { return cant; }

    // Vacia por completo la pila liberando memoria
    void vaciar() {
        T descarte;
        while (desapilar(descarte)) {}
    }
};