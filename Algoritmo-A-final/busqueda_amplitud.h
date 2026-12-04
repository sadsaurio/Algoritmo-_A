#pragma once
class BusquedaAmplitud : public AlgoritmoBusqueda {
public:
    bool resolver(const Estado& inicio, const Estado& meta, Pila<int>& camino, int limiteNodos = 1000000) override;
    std::string nombre() const override { return "BFS"; }
    bool esOptimo() const override { return true; }
};