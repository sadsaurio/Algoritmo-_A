#pragma once
class BusquedaProfundidad : public AlgoritmoBusqueda {
private:
    int profundidadMaxima;

public:
    explicit BusquedaProfundidad(int profundidadLimite = 24) : profundidadMaxima(profundidadLimite) {}
    bool resolver(const Estado& inicio, const Estado& meta, Pila<int>& camino, int limiteNodos = 1000000) override;
    std::string nombre() const override { return "DFS"; }
    bool esOptimo() const override { return false; }
};