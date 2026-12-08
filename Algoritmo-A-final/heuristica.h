#pragma once
#include "Estado.h"

// Clase base abstracta que define el calculo heuristico h(n) para el algoritmo A*
class Heuristica {
public:
    virtual ~Heuristica() {}
    virtual int calcular(const Estado& actual, const Estado& meta) const = 0;
    virtual const char* nombre() const = 0;
};

// Heuristica Distancia Manhattan: suma de distancias verticales y horizontales
class Manhattan : public Heuristica {
public:
    int calcular(const Estado& actual, const Estado& meta) const override;
    const char* nombre() const override { return "Distancia Manhattan"; }
};

// Heuristica Cero: convierte A* en busqueda de costo uniforme
class HeuristicaCero : public Heuristica {
public:
    int calcular(const Estado&, const Estado&) const override {
        return 0;
    }
    const char* nombre() const override { return "h = 0"; }
};

// Heuristica Hamming: cuenta cuantas piezas estan mal colocadas
class Hamming : public Heuristica {
public:
    int calcular(const Estado& actual, const Estado& meta) const override;
    const char* nombre() const override { return "Piezas mal colocadas"; }
};