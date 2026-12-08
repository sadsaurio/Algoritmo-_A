#pragma once
#include <stdexcept>

// Arreglo dinamico redimensionable usado para almacenar estados expandidos en A*
template <typename T>
class Arreglo_Dinamico {
private:
    T* datos;
    int cant;
    int cap;

    // Duplica la capacidad del arreglo cuando alcanza el limite
    void crecer() {
        int nuevaCapacidad = cap * 2;
        T* nuevo = new T[nuevaCapacidad];
        for (int i = 0; i < cant; i++) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
        cap = nuevaCapacidad;
    }

public:
    Arreglo_Dinamico() : datos(new T[16]), cant(0), cap(16) {}
    ~Arreglo_Dinamico() { delete[] datos; }
    Arreglo_Dinamico(const Arreglo_Dinamico&) = delete;
    Arreglo_Dinamico& operator=(const Arreglo_Dinamico&) = delete;

    // Agrega un elemento al final del arreglo
    void agregar(const T& elemento) {
        if (cant == cap) crecer();
        datos[cant++] = elemento;
    }

    T& operator[](int indice) {
        if (indice < 0 || indice >= cant) {
            throw std::out_of_range("Indice fuera de rango");
        }
        return datos[indice];
    }

    const T& operator[](int indice) const {
        if (indice < 0 || indice >= cant) {
            throw std::out_of_range("Indice fuera de rango");
        }
        return datos[indice];
    }

    int tamano() const { return cant; }
    void vaciar() { cant = 0; }
};