#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <string>
struct Color {
    unsigned char r, g, b;
    Color(unsigned char rojo = 255, unsigned char verde = 255, unsigned char azul = 255): r(rojo), g(verde), b(azul) {}
};
const Color BLANCO(255, 255, 255);
struct Boton {
    float x, y, ancho, alto;
    std::string etiqueta;
    bool contiene(float px, float py) const {
        return px >= x && px <= x + ancho && py >= y && py <= y + alto;
    }
};
enum Efecto { EFECTO_MOVER = 0, EFECTO_ERROR = 1, EFECTO_VICTORIA = 2 };
struct Evento {
    enum Tipo { CERRAR, CLIC, DIGITO };
    Tipo tipo;
    float x, y;
    int digito;
};
class Ventana {
private:
    static const int MAX_FUENTES = 12;
    ALLEGRO_DISPLAY* pantalla;
    ALLEGRO_EVENT_QUEUE* colaEventos;
    ALLEGRO_FONT* fuentes[MAX_FUENTES];
    int tamanosFuentes[MAX_FUENTES];
    int numFuentes;
    std::string rutaFuente;
    ALLEGRO_FONT* fuenteBasica;
    ALLEGRO_SAMPLE* muestras[3];
    bool audioActivo;
    bool abierta;
    void buscarFuente();
    ALLEGRO_FONT* obtenerFuente(int tamano);
    ALLEGRO_SAMPLE* crearMelodia(const double* frecuencias, int cantidad, double segundosPorNota);
public:
    static const int ANCHO = 560;
    static const int ALTO = 720;
    Ventana();
    ~Ventana();
    Ventana(const Ventana&) = delete;
    Ventana& operator=(const Ventana&) = delete;
    bool estaAbierta() const;
    void cerrar();
    bool sondear(Evento& evento);
    double tiempo() const;
    void limpiar();
    void mostrar();
    void texto(const std::string& contenido, float x, float y, int tamano,Color color = BLANCO, bool centrado = false);
    void textoCentrado(const std::string& contenido, float cx, float cy, int tamano, Color color = BLANCO);
    void dibujarPanel(float x, float y, float ancho, float alto, Color relleno);
    void dibujarBoton(const Boton& boton, bool activo = true);
    void dibujarTablero(const Estado& estado, float x, float y, float lado,int resaltado = -1, int seleccionado = -1);
    int celdaEn(float px, float py, float x, float y, float lado) const;
    void reproducir(Efecto efecto);
};