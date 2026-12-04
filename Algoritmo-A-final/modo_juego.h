#pragma once
#include <string>
struct ResultadoPartida {
    bool gano;
    int movimientos;
    int puntos;
};
class ModoJuego {
protected:
    Ventana& ventana;
    AlgoritmoBusqueda& solucionador;
public:
    ModoJuego(Ventana& ventanaJuego, AlgoritmoBusqueda& solucionadorUsado): ventana(ventanaJuego), solucionador(solucionadorUsado) {}
    virtual ~ModoJuego() {}
    virtual std::string nombre() const = 0;
    virtual ResultadoPartida ejecutar() = 0;
};