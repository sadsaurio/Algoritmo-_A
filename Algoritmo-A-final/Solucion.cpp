#include "Solucion.h"

bool Solucion::resolver(const Estado& inicio, const Estado& meta, Pila<int>& camino, int maxNodos) const {
    camino.vaciar();
    if (!inicio.esAlcanzable(meta)) return false;
    if (inicio.esIgual(meta)) return true;

    ColaPrioridad<NodoBusqueda> abiertos;
    TablaHash cerrados(4099);
    Arreglo_Dinamico<NodoBusqueda> historial;

    int h0 = heuristica ? heuristica->calcular(inicio, meta) : 0;
    NodoBusqueda raiz{ inicio, 0, h0, h0, -1, -1 };
    abiertos.insertar(raiz);
    cerrados.poner(inicio.codificar(), 0);

    while (!abiertos.estaVacia() && historial.tamano() < maxNodos) {
        NodoBusqueda actual;
        abiertos.extraerMinimo(actual);

        int idxActual = historial.tamano();
        historial.agregar(actual);

        if (actual.estado.esIgual(meta)) {
            int cursor = idxActual;
            while (cursor != -1 && historial[cursor].dirMovimiento != -1) {
                camino.apilar(historial[cursor].dirMovimiento);
                cursor = historial[cursor].padre;
            }
            return true;
        }

        for (int dir = 0; dir < 4; dir++) {
            Estado sucesor = actual.estado;
            if (!sucesor.moverVacio(dir)) continue;

            int nuevoG = actual.g + 1;
            long clave = sucesor.codificar();
            int gPrevio = 0;

            if (!cerrados.obtener(clave, gPrevio) || nuevoG < gPrevio) {
                cerrados.poner(clave, nuevoG);
                int hVal = heuristica ? heuristica->calcular(sucesor, meta) : 0;
                NodoBusqueda nodoSuc{ sucesor, nuevoG, hVal, nuevoG + hVal, idxActual, dir };
                abiertos.insertar(nodoSuc);
            }
        }
    }
    return false;
}

int Solucion::sugMovi(const Estado& actual, const Estado& meta) const {
    Pila<int> camino;
    if (resolver(actual, meta, camino, 50000)) {
        int primeraDir = -1;
        if (camino.desapilar(primeraDir)) return primeraDir;
    }
    return -1;
}