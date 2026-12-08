#include "Tablas_Hash.h"

int TablaHash::indiceDe(long clave) const {
    long absClave = clave < 0 ? -clave : clave;
    return static_cast<int>(absClave % numCubetas);
}

TablaHash::TablaHash(int cubetasInici) : numCubetas(cubetasInici), numElementos(0) {
    cubetas = new Nodo * [numCubetas];
    for (int i = 0; i < numCubetas; i++) cubetas[i] = nullptr;
}

TablaHash::~TablaHash() {
    for (int i = 0; i < numCubetas; i++) {
        Nodo* actual = cubetas[i];
        while (actual != nullptr) {
            Nodo* temp = actual;
            actual = actual->sig;
            delete temp;
        }
    }
    delete[] cubetas;
}

bool TablaHash::obtener(long clave, int& valor) const {
    int idx = indiceDe(clave);
    Nodo* actual = cubetas[idx];
    while (actual != nullptr) {
        if (actual->clave == clave) {
            valor = actual->valor;
            return true;
        }
        actual = actual->sig;
    }
    return false;
}

void TablaHash::poner(long clave, int valor) {
    int idx = indiceDe(clave);
    Nodo* actual = cubetas[idx];
    while (actual != nullptr) {
        if (actual->clave == clave) {
            actual->valor = valor;
            return;
        }
        actual = actual->sig;
    }
    Nodo* nuevo = new Nodo{ clave, valor, cubetas[idx] };
    cubetas[idx] = nuevo;
    numElementos++;
}

bool TablaHash::eliminar(long clave) {
    int idx = indiceDe(clave);
    Nodo* actual = cubetas[idx];
    Nodo* previo = nullptr;
    while (actual != nullptr) {
        if (actual->clave == clave) {
            if (previo) previo->sig = actual->sig;
            else cubetas[idx] = actual->sig;
            delete actual;
            numElementos--;
            return true;
        }
        previo = actual;
        actual = actual->sig;
    }
    return false;
}