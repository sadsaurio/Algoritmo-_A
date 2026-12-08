#pragma once
#include <utility>

// Cola de prioridad (Min-Heap) usada por A* para extraer el estado con menor f(n)
template <typename T>
class ColaPrioridad {
private:
    T* datos;
    int cant;
    int cap;

    // Flota un nodo hacia arriba para mantener el minimo en la raiz
    void subir(int i) {
        while (i > 0) {
            int padre = (i - 1) / 2;
            if (!(datos[i] < datos[padre])) break;
            std::swap(datos[i], datos[padre]);
            i = padre;
        }
    }

    // Hunde un nodo hacia abajo tras extraer la raiz
    void bajar(int i) {
        while (true) {
            int izq = 2 * i + 1;
            int der = 2 * i + 2;
            int menor = i;
            if (izq < cant && datos[izq] < datos[menor]) menor = izq;
            if (der < cant && datos[der] < datos[menor]) menor = der;
            if (menor == i) break;
            std::swap(datos[i], datos[menor]);
            i = menor;
        }
    }

    void crecer() {
        int nuevaCapacidad = cap * 2;
        T* nuevo = new T[nuevaCapacidad];
        for (int i = 0; i < cant; i++) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
        cap = nuevaCapacidad;
    }

public:
    ColaPrioridad() : datos(new T[64]), cant(0), cap(64) {}
    ~ColaPrioridad() { delete[] datos; }
    ColaPrioridad(const ColaPrioridad&) = delete;
    ColaPrioridad& operator=(const ColaPrioridad&) = delete;

    // Inserta un estado en la cola de prioridad
    void insertar(const T& elemento) {
        if (cant == cap) crecer();
        datos[cant] = elemento;
        subir(cant++);
    }

    // Extrae el estado con menor costo estimado f(n)
    bool extraerMinimo(T& salida) {
        if (cant == 0) return false;
        salida = datos[0];
        datos[0] = datos[--cant];
        if (cant > 0) bajar(0);
        return true;
    }

    bool estaVacia() const { return cant == 0; }
    int tamano() const { return cant; }
    void vaciar() { cant = 0; }
};