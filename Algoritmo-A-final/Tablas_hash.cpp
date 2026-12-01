#include "Tablas_Hash.h"
#include <cstdlib>

TablaHash::TablaHash(int cubetasInici) {
    numCubetas = sigPrimo(cubetasInici);
    numElem = 0;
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

int TablaHash::indiceDe(long clave) const {
    long h = clave % numCubetas;
    return static_cast<int>(h < 0 ? h + numCubetas : h);
}

int TablaHash::sigPrimo(int n) {
    if (n <= 2) return 2;
    if (n % 2 == 0) n++;
    while (true) {
        bool esPrimo = true;
        for (int i = 3; i * i <= n; i += 2) {
            if (n % i == 0) {
                esPrimo = false;
                break;
            }
        }
        if (esPrimo) return n;
        n += 2;
    }
}

void TablaHash::redistribuir(int nuvNumCubetas) {
    int viejoNum = numCubetas;
    Nodo** viejasCubetas = cubetas;

    numCubetas = sigPrimo(nuvNumCubetas);
    cubetas = new Nodo * [numCubetas];
    for (int i = 0; i < numCubetas; i++) cubetas[i] = nullptr;

    for (int i = 0; i < viejoNum; i++) {
        Nodo* actual = viejasCubetas[i];
        while (actual != nullptr) {
            Nodo* siguiente = actual->sig;
            int idx = indiceDe(actual->clave);
            actual->sig = cubetas[idx];
            cubetas[idx] = actual;
            actual = siguiente;
        }
    }
    delete[] viejasCubetas;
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
    if (factorCarga() > 0.75) {
        redistribuir(numCubetas * 2);
    }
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
    numElem++;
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
            numElem--;
            return true;
        }
        previo = actual;
        actual = actual->sig;
    }
    return false;
}