#include "Heuristica.h"
#include <cmath>

int Manhattan::calcular(const Estado& actual, const Estado& meta) const {
    int distancia = 0;
    for (int i = 0; i < 9; i++) {
        int val = actual.obtenerCelda(i);
        if (val == 0) continue;
        int posMeta = meta.posicionDe(val);
        distancia += std::abs((i / 3) - (posMeta / 3)) + std::abs((i % 3) - (posMeta % 3));
    }
    return distancia;
}

int Hamming::calcular(const Estado& actual, const Estado& meta) const {
    int malColocadas = 0;
    for (int i = 0; i < 9; i++) {
        int val = actual.obtenerCelda(i);
        if (val != 0 && val != meta.obtenerCelda(i)) malColocadas++;
    }
    return malColocadas;
}