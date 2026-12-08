#include "Estado.h"
#include <cstdlib>
#include <cmath>

Estado::Estado() {
    for (int i = 0; i < 8; i++) celdas[i] = i + 1;
    celdas[8] = 0;
}

Estado::Estado(const int valores[9]) {
    for (int i = 0; i < 9; i++) celdas[i] = valores[i];
}

int Estado::contarInv() const {
    int inv = 0;
    for (int i = 0; i < 8; i++) {
        if (celdas[i] == 0) continue;
        for (int j = i + 1; j < 9; j++) {
            if (celdas[j] != 0 && celdas[i] > celdas[j]) inv++;
        }
    }
    return inv;
}

int Estado::obtenerCelda(int indice) const {
    return (indice >= 0 && indice < 9) ? celdas[indice] : -1;
}

int Estado::posicionDe(int valor) const {
    for (int i = 0; i < 9; i++) {
        if (celdas[i] == valor) return i;
    }
    return -1;
}

int Estado::posicionVacio() const {
    return posicionDe(0);
}

int Estado::indiceVecVAcio(int direccion) const {
    int pos = posicionVacio();
    int fila = pos / 3;
    int col = pos % 3;
    if (direccion == 0 && fila > 0) return pos - 3; // Arriba
    if (direccion == 1 && fila < 2) return pos + 3; // Abajo
    if (direccion == 2 && col > 0) return pos - 1;  // Izquierda
    if (direccion == 3 && col < 2) return pos + 1;  // Derecha
    return -1;
}

bool Estado::moverVacio(int direccion) {
    int posVacio = posicionVacio();
    int destino = indiceVecVAcio(direccion);
    if (destino == -1) return false;
    intercambiarCeldas(posVacio, destino);
    return true;
}

bool Estado::moverFicha(int indiceFicha) {
    if (indiceFicha < 0 || indiceFicha >= 9) return false;
    int posVacio = posicionVacio();
    int f1 = indiceFicha / 3, c1 = indiceFicha % 3;
    int f2 = posVacio / 3, c2 = posVacio % 3;
    if (std::abs(f1 - f2) + std::abs(c1 - c2) == 1) {
        intercambiarCeldas(indiceFicha, posVacio);
        return true;
    }
    return false;
}

void Estado::intercambiarCeldas(int a, int b) {
    int temp = celdas[a];
    celdas[a] = celdas[b];
    celdas[b] = temp;
}

bool Estado::esIgual(const Estado& otro) const {
    for (int i = 0; i < 9; i++) {
        if (celdas[i] != otro.celdas[i]) return false;
    }
    return true;
}

bool Estado::esAlcanzable(const Estado& meta) const {
    return (contarInv() % 2) == (meta.contarInv() % 2);
}

long Estado::codificar() const {
    long codigo = 0;
    for (int i = 0; i < 9; i++) codigo = codigo * 10 + celdas[i];
    return codigo;
}

Estado Estado::aleatorio(const Estado& base, int pasos) {
    Estado actual = base;
    int ultimaDir = -1;
    for (int i = 0; i < pasos; i++) {
        int dir = std::rand() % 4;
        if ((dir == 0 && ultimaDir == 1) || (dir == 1 && ultimaDir == 0) ||
            (dir == 2 && ultimaDir == 3) || (dir == 3 && ultimaDir == 2)) {
            i--;
            continue;
        }
        if (actual.moverVacio(dir)) ultimaDir = dir;
        else i--;
    }
    return actual;
}