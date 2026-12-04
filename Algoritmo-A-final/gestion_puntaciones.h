#pragma once
#include <string>
struct RegistroPuntuacion {
    std::string alias;
    int puntos;
    std::string fecha;
};
class GestionPuntuaciones {
private:
    ArbolAVL<std::string, RegistroPuntuacion> jugadores;
    std::string rutaArchivo;
    void cargar();
    bool guardar() const;
    static std::string fechaActual();
public:
    explicit GestionPuntuaciones(const std::string& ruta);
    bool registrarPuntos(const std::string& alias, int puntos);
    void mostrarReporte();
    int puntosDe(const std::string& alias);
    int numeroJugadores() const { return jugadores.tamano(); }
    int alturaDelArbol() const { return jugadores.altura(); }
    static bool aliasValido(const std::string& alias);
};