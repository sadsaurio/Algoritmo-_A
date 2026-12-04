#pragma once
class ArbolEstados {
private:
    const Heuristica& heuristica;
    int verticesGenerados;
public:
    explicit ArbolEstados(const Heuristica& heuristicaUsada): heuristica(heuristicaUsada), verticesGenerados(0) {}
    int sugerirMovimiento(const Estado& actual, const Estado& meta, int presupuestoNodos);
    int obtenerVerticesGenerados() const { return verticesGenerados; }
};