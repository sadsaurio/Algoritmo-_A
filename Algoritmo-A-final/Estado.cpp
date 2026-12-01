#include "Estado.h"
#include <cstdlib>
#include <cmath>
#include <utility>

Estado::Estado() {
    for (int i = 0; i < 8; i++) celdas[i] = i + 1;
    celdas[8] = 0;
}

Estado::Estado(const int valores[9]) {
    for (int i = 0; i < 9; i++) celdas[i] = valores[i];
}

int Estado::obtenerCelda(int indice) const {
    if (indice < 0 || indice >= 9) return -1;
    return celdas[indice];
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

// 0: Arriba, 1: Abajo, 2: Izquierda, 3: Derecha
int Estado::indiceVecVacio(int direccion) const {
    int vacio = posicionVacio();
    int fila = vacio / 3;
    int col = vacio % 3;

    if (direccion == 0 && fila > 0) return (fila - 1) * 3 + col;
    if (direccion == 1 && fila < 2) return (fila + 1) * 3 + col;
    if (direccion == 2 && col > 0)  return fila * 3 + (col - 1);
    if (direccion == 3 && col < 2)  return fila * 3 + (col + 1);
    return -1;
}

bool Estado::moverVacio(int direccion) {
    int vecino = indiceVecVacio(direccion);
    if (vecino == -1) return false;
    int vacio = posicionVacio();
    std::swap(celdas[vacio], celdas[vecino]);
    return true;
}

bool Estado::moverFicha(int indiceFicha) {
    if (indiceFicha < 0 || indiceFicha >= 9) return false;
    int vacio = posicionVacio();
    if (indiceFicha == vacio) return false;

    int filaF = indiceFicha / 3, colF = indiceFicha % 3;
    int filaV = vacio / 3, colV = vacio % 3;

    // Verifica que sea adyacente (distancia Manhattan == 1)
    if (std::abs(filaF - filaV) + std::abs(colF - colV) == 1) {
        std::swap(celdas[vacio], celdas[indiceFicha]);
        return true;
    }
    return false;
}

void Estado::intercambiarCeldas(int a, int b) {
    if (a >= 0 && a < 9 && b >= 0 && b < 9) {
        std::swap(celdas[a], celdas[b]);
    }
}

bool Estado::esIgual(const Estado& otro) const {
    for (int i = 0; i < 9; i++) {
        if (celdas[i] != otro.celdas[i]) return false;
    }
    return true;
}

int Estado::contarInv() const {
    int inv = 0;
    for (int i = 0; i < 9; i++) {
        if (celdas[i] == 0) continue;
        for (int j = i + 1; j < 9; j++) {
            if (celdas[j] == 0) continue;
            if (celdas[i] > celdas[j]) inv++;
        }
    }
    return inv;
}

bool Estado::esAlcanzable(const Estado& meta) const {
    return (this->contarInv() % 2) == (meta.contarInv() % 2);
}

long Estado::codificar() const {
    long codigo = 0;
    for (int i = 0; i < 9; i++) {
        codigo = codigo * 10 + celdas[i];
    }
    return codigo;
}

Estado Estado::aleatorio(const Estado& base, int pasos) {
    Estado resultado = base;
    int ultimaDir = -1;
    const int opuesta[4] = { 1, 0, 3, 2 };

    for (int i = 0; i < pasos; i++) {
        int dir = rand() % 4;
        if (ultimaDir != -1 && dir == opuesta[ultimaDir]) {
            dir = (dir + 1) % 4;
        }
        if (resultado.moverVacio(dir)) {
            ultimaDir = dir;
        }
    }
    return resultado;
}