#pragma once

// Tabla Hash con encadenamiento para verificar en O(1) si un tablero ya fue explorado
class TablaHash {
private:
    struct Nodo {
        long clave;
        int valor;
        Nodo* sig;
    };
    Nodo** cubetas;
    int numCubetas;
    int numElementos;

    int indiceDe(long clave) const; // Funcion hash

public:
    explicit TablaHash(int cubetasInici = 1009);
    ~TablaHash();
    TablaHash(const TablaHash&) = delete;
    TablaHash& operator=(const TablaHash&) = delete;

    bool obtener(long clave, int& valor) const; // Busca la clave
    void poner(long clave, int valor);          // Inserta o actualiza la clave
    bool eliminar(long clave);
    int tamano() const { return numElementos; }
    int totalCubetas() const { return numCubetas; }
    double factorCarga() const { return static_cast<double>(numElementos) / numCubetas; }
};