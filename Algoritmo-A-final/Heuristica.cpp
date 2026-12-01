#include "Heuristica.h"
#include <cstdlib>

int Manhattan::calcular(const Estado& actual, const Estado& meta) const {
    int distanciaTotal = 0;
    for (int ficha = 1; ficha <= 8; ficha++) {
        int posActual = actual.posicionDe(ficha);
        int posMeta = meta.posicionDe(ficha);

        int filaA = posActual / 3, colA = posActual % 3;
        int filaM = posMeta / 3, colM = posMeta % 3;

        distanciaTotal += std::abs(filaA - filaM) + std::abs(colA - colM);
    }
    return distanciaTotal;
}

int Hamming::calcular(const Estado& actual, const Estado& meta) const {
    int malColocadas = 0;
    for (int i = 0; i < 9; i++) {
        int ficha = actual.obtenerCelda(i);
        if (ficha != 0 && ficha != meta.obtenerCelda(i)) {
            malColocadas++;
        }
    }
    return malColocadas;
}