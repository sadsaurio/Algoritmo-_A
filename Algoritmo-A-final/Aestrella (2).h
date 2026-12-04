#pragma once
class AEstrella : public AlgoritmoBusqueda {
private:
    const Heuristica* heuristica;
public:
    explicit AEstrella(const Heuristica* heuristicaUsada);
    void cambiarHeuristica(const Heuristica* nueva);
    bool resolver(const Estado& inicio, const Estado& meta, Pila<int>& camino, int limiteNodos = 1000000) override;
    std::string nombre() const override { return std::string("A* ") + heuristica->nombre(); }
    bool esOptimo() const override { return true; }
};
class Dijkstra : public AEstrella {
private:
    static const Heuristica* heuristicaNula();
public:
    Dijkstra() : AEstrella(heuristicaNula()) {}
    std::string nombre() const override { return "Dijkstra"; }
};