#pragma once
class ModoManual : public ModoJuego {
private:
    const Nivel& nivel;
    ArbolEstados arbolPistas;
    Estado meta;
    Estado actual;
    int movimientos;
    int pistasUsadas;
    int optimo;
    int limite;
    int fichaSugerida;
    std::string mensaje;
    void nuevaPartida();
    void intentarMover(int indice);
    void pedirPista();
    void dibujarPantalla(const Boton botones[3]);
    void pantallaFinal(const std::string& titulo, const std::string& detalle, const Boton botones[3]);
public:
    ModoManual(Ventana& ventanaJuego, AlgoritmoBusqueda& solucionadorUsado, const Nivel& nivelElegido,const Heuristica& heuristica);
    std::string nombre() const override { return "Manual"; }
    ResultadoPartida ejecutar() override;
};