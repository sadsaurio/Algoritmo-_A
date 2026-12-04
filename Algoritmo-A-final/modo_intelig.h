#pragma once
#pragma once
class ModoInteligente : public ModoJuego {
private:
    enum Fase { EDITANDO, MOSTRANDO, COMPARANDO };
    static const int NUM_ALGORITMOS = 5;
    static const int LIMITE_NODOS = 300000;
    struct FilaComparacion {
        std::string nombre;
        bool resuelto;
        int movimientos;
        int nodos;
        double milisegundos;
    };
    Hamming hamming;
    AEstrella aEstrellaHamming;
    Dijkstra dijkstra;
    BusquedaAmplitud amplitud;
    BusquedaProfundidad profundidad;
    AlgoritmoBusqueda* algoritmos[NUM_ALGORITMOS];
    int algoritmoElegido;
    FilaComparacion filas[NUM_ALGORITMOS];
    Fase fase;
    Estado inicio;
    Estado meta;
    Estado actual;
    ArregloDinamico<int> pasos;
    int pasoActual;
    bool automatico;
    double ultimoPasoAuto;
    int tableroSeleccionado;
    int celdaSeleccionada;
    std::string mensaje;
    void resolver();
    void comparar();
    void irAPaso(int destino);
    void escribirDigito(int digito);
    void dibujarEdicion(const Boton botones[4], const Boton& selector);
    void dibujarSolucion(const Boton botones[4]);
    void dibujarComparacion(const Boton& volver);
public:
    ModoInteligente(Ventana& ventanaJuego, AlgoritmoBusqueda& solucionadorUsado);
    std::string nombre() const override { return "Inteligente"; }
    ResultadoPartida ejecutar() override;
};