#pragma once

// Representa un tablero de 3x3 del 8-Puzzle, sus fichas, movimientos posibles y comparacion
class Estado {
private:
    int celdas[9];
    int contarInv() const; // Cuenta inversiones para verificar paridad de solucion

public:
    Estado();
    explicit Estado(const int valores[9]);
    int obtenerCelda(int indice) const;
    int posicionDe(int valor) const;       // Devuelve el indice (0..8) donde esta el valor buscado
    int posicionVacio() const;
    int indiceVecVAcio(int direccion) const;
    bool moverVacio(int direccion);
    bool moverFicha(int indiceFicha);
    void intercambiarCeldas(int a, int b);
    bool esIgual(const Estado& otro) const;
    bool esAlcanzable(const Estado& meta) const; // Solo llega si ambos tienen la misma paridad
    long codificar() const;
    static Estado aleatorio(const Estado& base, int pasos);
};