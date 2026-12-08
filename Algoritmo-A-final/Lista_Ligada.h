#pragma once
#include <utility>
#include <stdexcept>

// Lista simplemente ligada usada para guardar, acumular y ordenar puntuaciones
template <typename T>
class Lista_Ligada {
private:
    struct Nodo {
        T dato;
        Nodo* sig;
        explicit Nodo(const T& d) : dato(d), sig(nullptr) {}
    };
    Nodo* cabeza;
    Nodo* cola;
    int cant;

public:
    Lista_Ligada() : cabeza(nullptr), cola(nullptr), cant(0) {}
    ~Lista_Ligada() { vaciar(); }
    Lista_Ligada(const Lista_Ligada&) = delete;
    Lista_Ligada& operator=(const Lista_Ligada&) = delete;

    // Agrega un nuevo nodo al final de la lista
    void agregar(const T& dato) {
        Nodo* nuevo = new Nodo(dato);
        if (cola == nullptr) cabeza = cola = nuevo;
        else {
            cola->sig = nuevo;
            cola = nuevo;
        }
        cant++;
    }

    // Devuelve referencia modificable al elemento en el indice dado
    T& obtener(int indice) {
        if (indice < 0 || indice >= cant) {
            throw std::out_of_range("Indice fuera de rango");
        }
        Nodo* actual = cabeza;
        for (int i = 0; i < indice; i++) actual = actual->sig;
        return actual->dato;
    }

    const T& obtener(int indice) const {
        if (indice < 0 || indice >= cant) {
            throw std::out_of_range("Indice fuera de rango");
        }
        const Nodo* actual = cabeza;
        for (int i = 0; i < indice; i++) actual = actual->sig;
        return actual->dato;
    }

    int tamano() const { return cant; }

    template <typename F>
    void paraCada(F funcion) const {
        for (const Nodo* actual = cabeza; actual != nullptr; actual = actual->sig) {
            funcion(actual->dato);
        }
    }

    // Libera todos los nodos
    void vaciar() {
        while (cabeza != nullptr) {
            Nodo* temporal = cabeza;
            cabeza = cabeza->sig;
            delete temporal;
        }
        cola = nullptr;
        cant = 0;
    }

    // Ordena la lista usando Merge Sort de mayor a menor puntuacion
    void ordenar(bool (*precede)(const T&, const T&)) {
        cabeza = ordenarNodos(cabeza, precede);
        cola = cabeza;
        while (cola != nullptr && cola->sig != nullptr) {
            cola = cola->sig;
        }
    }

private:
    static Nodo* mezclar(Nodo* a, Nodo* b, bool (*precede)(const T&, const T&)) {
        Nodo* resultado = nullptr;
        Nodo** ultimo = &resultado;
        while (a != nullptr && b != nullptr) {
            if (precede(b->dato, a->dato)) {
                *ultimo = b;
                b = b->sig;
            }
            else {
                *ultimo = a;
                a = a->sig;
            }
            ultimo = &(*ultimo)->sig;
        }
        *ultimo = (a != nullptr) ? a : b;
        return resultado;
    }

    static Nodo* ordenarNodos(Nodo* inicio, bool (*precede)(const T&, const T&)) {
        if (inicio == nullptr || inicio->sig == nullptr) return inicio;
        Nodo* lento = inicio;
        Nodo* rapido = inicio->sig;
        while (rapido != nullptr && rapido->sig != nullptr) {
            lento = lento->sig;
            rapido = rapido->sig->sig;
        }
        Nodo* segundaMitad = lento->sig;
        lento->sig = nullptr;
        return mezclar(ordenarNodos(inicio, precede), ordenarNodos(segundaMitad, precede), precede);
    }
};