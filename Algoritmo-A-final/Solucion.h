#pragma once
#include "Estado.h"
#include "Heuristica.h"
#include "Cola_Prioridad.h"
#include "Tablas_Hash.h"
#include "Arreglo_Dinamico.h"
#include "Pila.h"

struct NodoBusqueda {
    Estado estado;
    int g;
    int h;
    int f;
    int padre;
    int dirMovimiento;

    bool operator<(const NodoBusqueda& otro) const {
        if (f != otro.f) return f < otro.f;
        return h < otro.h;
    }
};

class Solucion {
private:
    const Heuristica* heuristica;

public:
    explicit Solucion(const Heuristica* h) : heuristica(h) {}
    void cambiarHeuristica(const Heuristica* nuevaH) { heuristica = nuevaH; }
    bool resolver(const Estado& inicio, const Estado& meta, Pila<int>& camino, int maxNodos = 200000) const;
    int sugMovi(const Estado& actual, const Estado& meta) const;
};