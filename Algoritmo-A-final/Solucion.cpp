#include "Solucion.h"
#include "Cola_Prioridad.h"
#include "Tablas_Hash.h"
#include "Arreglo_Dinamico.h"

// Estructura auxiliar para ordenar estados en la Cola de Prioridad (Min-Heap)
struct NodoBusqueda {
    int idNodo;
    int f;
    bool operator<(const NodoBusqueda& otro) const {
        return f < otro.f;
    }
};

// Estructura para reconstruir el camino hacia atras
struct RegistroTraza {
    Estado estado;
    int g;
    int idPadre;
    int movDesdePadre;
};

Solucion::Solucion(const Heuristica* heuristicaUsada)
    : heuristica(heuristicaUsada), nodosExpandidos(0) {
}

void Solucion::cambiarHeuristica(const Heuristica* nueva) {
    heuristica = nueva;
}

int Solucion::obtNodosEx() const {
    return nodosExpandidos;
}

bool Solucion::resolver(const Estado& inicio, const Estado& meta, Pila<int>& camino, int limiteNodos) {
    camino.vaciar();
    nodosExpandidos = 0;

    if (!inicio.esAlcanzable(meta)) return false;
    if (inicio.esIgual(meta)) return true;

    ColaPrioridad<NodoBusqueda> abiertos;
    TablaHash mejorG(4099);
    Arreglo_Dinamico<RegistroTraza> historial;

    int hInicial = heuristica ? heuristica->calcular(inicio, meta) : 0;
    historial.agregar({ inicio, 0, -1, -1 });
    abiertos.insertar({ 0, hInicial });
    mejorG.poner(inicio.codificar(), 0);

    NodoBusqueda actual;
    while (abiertos.extraerMinimo(actual)) {
        RegistroTraza regActual = historial[actual.idNodo];

        // Si ya llegamos al tablero meta, apilamos los movimientos de regreso
        if (regActual.estado.esIgual(meta)) {
            int cursor = actual.idNodo;
            while (historial[cursor].idPadre != -1) {
                camino.apilar(historial[cursor].movDesdePadre);
                cursor = historial[cursor].idPadre;
            }
            return true;
        }

        int gRegistrado = 0;
        if (mejorG.obtener(regActual.estado.codificar(), gRegistrado) && regActual.g > gRegistrado) {
            continue;
        }

        nodosExpandidos++;
        if (nodosExpandidos > limiteNodos) break;

        // Expandir las 4 direcciones posibles del hueco (0: Arriba, 1: Abajo, 2: Izq, 3: Der)
        for (int dir = 0; dir < 4; dir++) {
            Estado sucesor = regActual.estado;
            if (sucesor.moverVacio(dir)) {
                int nuevoG = regActual.g + 1;
                long codigo = sucesor.codificar();
                int gPrevio = 0;

                if (!mejorG.obtener(codigo, gPrevio) || nuevoG < gPrevio) {
                    mejorG.poner(codigo, nuevoG);
                    int nuevoId = historial.tamano();
                    historial.agregar({ sucesor, nuevoG, actual.idNodo, dir });
                    int h = heuristica ? heuristica->calcular(sucesor, meta) : 0;
                    abiertos.insertar({ nuevoId, nuevoG + h });
                }
            }
        }
    }
    return false;
}

int Solucion::sugMovi(const Estado& actual, const Estado& meta) {
    Pila<int> camino;
    // Busca con un limite controlado de nodos para dar una sugerencia rapida
    if (resolver(actual, meta, camino, 50000)) {
        int primerPaso = -1;
        if (camino.desapilar(primerPaso)) {
            return primerPaso;
        }
    }
    return -1;
}