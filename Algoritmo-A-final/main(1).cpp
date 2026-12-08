#define _CRT_SECURE_NO_WARNINGS
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

// Inclusión de las estructuras y clases del proyecto
#include "Estado.h"
#include "Heuristica.h"
#include "Solucion.h"
#include "Pila.h"
#include "Lista_Ligada.h"
#include "Arreglo_Dinamico.h"
#include "ArbolA.h"

// Estados de navegación del programa
enum Pantalla {
    PANTALLA_MENU,
    PANTALLA_ALIAS,
    PANTALLA_MANUAL,
    PANTALLA_INTELIGENTE,
    PANTALLA_RECORDS
};

// Estructura para almacenar los récords de jugadores en archivo y Lista Ligada
struct RegistroJugador {
    std::string alias;
    int puntos;
    std::string fecha;
};

// Comparador para ordenar de mayor a menor puntuación
bool compararPuntos(const RegistroJugador& a, const RegistroJugador& b) {
    return a.puntos > b.puntos;
}

// Obtiene la fecha actual en formato DD/MM/AAAA
std::string obtenerFechaActual() {
    time_t t = time(nullptr);
    tm* tiempoLocal = localtime(&t);
    char buffer[20];
    snprintf(buffer, sizeof(buffer), "%02d/%02d/%04d",
        tiempoLocal->tm_mday, tiempoLocal->tm_mon + 1, tiempoLocal->tm_year + 1900);
    return std::string(buffer);
}

// Carga los registros desde el archivo de texto hacia la Lista Ligada
void cargarRecords(const char* rutaArchivo, Lista_Ligada<RegistroJugador>& lista) {
    lista.vaciar();
    std::ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) return;

    std::string linea;
    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;
        std::stringstream ss(linea);
        RegistroJugador reg;
        std::string puntosStr;
        if (std::getline(ss, reg.alias, '|') &&
            std::getline(ss, puntosStr, '|') &&
            std::getline(ss, reg.fecha)) {
            reg.puntos = std::atoi(puntosStr.c_str());
            lista.agregar(reg);
        }
    }
    archivo.close();
    lista.ordenar(compararPuntos);
}

// Guarda o acumula puntos de un jugador en el archivo de texto
void guardarPuntuacion(const char* rutaArchivo, const std::string& alias, int puntosGanados) {
    Lista_Ligada<RegistroJugador> lista;
    cargarRecords(rutaArchivo, lista);

    Arreglo_Dinamico<RegistroJugador> temporal;
    bool encontrado = false;
    std::string hoy = obtenerFechaActual();

    for (int i = 0; i < lista.tamano(); i++) {
        RegistroJugador r = lista.obtener(i);
        if (r.alias == alias) {
            r.puntos += puntosGanados;
            r.fecha = hoy;
            encontrado = true;
        }
        temporal.agregar(r);
    }

    if (!encontrado) {
        RegistroJugador nuevo = { alias, puntosGanados, hoy };
        temporal.agregar(nuevo);
    }

    std::ofstream archivo(rutaArchivo, std::ios::trunc);
    for (int i = 0; i < temporal.tamano(); i++) {
        archivo << temporal[i].alias << "|"
            << temporal[i].puntos << "|"
            << temporal[i].fecha << "\n";
    }
    archivo.close();
}

// Configura el tablero meta y la dificultad según el nivel seleccionado (1 o 2)
void configurarNivel(int nivel, Estado& meta, Estado& actual) {
    if (nivel == 1) {
        int arrMeta1[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 0 };
        meta = Estado(arrMeta1);
        actual = Estado::aleatorio(meta, 25);
    }
    else {
        int arrMeta2[9] = { 1, 2, 3, 8, 0, 4, 7, 6, 5 }; // Meta en espiral
        meta = Estado(arrMeta2);
        actual = Estado::aleatorio(meta, 45);
    }
}

// Dibuja un botón gris clásico con marco negro sólido y texto negro
void dibujarBotonGris(ALLEGRO_FONT* fuente, float x, float y, float w, float h, const char* texto) {
    // Sombra sutil inferior/derecha
    al_draw_filled_rectangle(x + 3, y + 3, x + w + 3, y + h + 3, al_map_rgb(110, 110, 110));
    // Fondo gris del botón
    al_draw_filled_rectangle(x, y, x + w, y + h, al_map_rgb(195, 195, 195));
    // Marco negro sólido
    al_draw_rectangle(x, y, x + w, y + h, al_map_rgb(0, 0, 0), 2.5f);
    // Texto negro centrado
    al_draw_text(fuente, al_map_rgb(0, 0, 0), x + w / 2.0f,
        y + (h - al_get_font_line_height(fuente)) / 2.0f,
        ALLEGRO_ALIGN_CENTER, texto);
}

// Verifica si el clic (mx, my) cayó dentro de un rectángulo
bool clicEnRect(int mx, int my, float x, float y, float w, float h) {
    return (mx >= x && mx <= x + w && my >= y && my <= y + h);
}

// Dibuja la cuadrícula de 3x3 con estilo gris y marcos negros
void dibujarTableroGris(ALLEGRO_FONT* fuenteGrande, const Estado& tablero,
    float origenX, float origenY, float tamCelda, int celdaSeleccionada = -1) {
    // Marco exterior negro del tablero
    al_draw_filled_rectangle(origenX - 4, origenY - 4,
        origenX + tamCelda * 3 + 4, origenY + tamCelda * 3 + 4,
        al_map_rgb(150, 150, 150));
    al_draw_rectangle(origenX - 4, origenY - 4,
        origenX + tamCelda * 3 + 4, origenY + tamCelda * 3 + 4,
        al_map_rgb(0, 0, 0), 3.0f);

    for (int i = 0; i < 9; i++) {
        int fila = i / 3;
        int col = i % 3;
        float x = origenX + col * tamCelda;
        float y = origenY + fila * tamCelda;
        int valor = tablero.obtenerCelda(i);

        if (valor == 0) {
            // Espacio vacío en gris oscuro con borde negro
            al_draw_filled_rectangle(x + 2, y + 2, x + tamCelda - 2, y + tamCelda - 2, al_map_rgb(130, 130, 130));
            al_draw_rectangle(x + 2, y + 2, x + tamCelda - 2, y + tamCelda - 2, al_map_rgb(0, 0, 0), 2.0f);
        }
        else {
            // Ficha gris claro (o gris resaltado si está seleccionada) con marco negro
            ALLEGRO_COLOR colorFicha = (i == celdaSeleccionada)
                ? al_map_rgb(165, 165, 165)
                : al_map_rgb(210, 210, 210);
            al_draw_filled_rectangle(x + 2, y + 2, x + tamCelda - 2, y + tamCelda - 2, colorFicha);
            al_draw_rectangle(x + 2, y + 2, x + tamCelda - 2, y + tamCelda - 2, al_map_rgb(0, 0, 0), 2.5f);

            char num[4];
            snprintf(num, sizeof(num), "%d", valor);
            al_draw_text(fuenteGrande, al_map_rgb(0, 0, 0),
                x + tamCelda / 2.0f,
                y + (tamCelda - al_get_font_line_height(fuenteGrande)) / 2.0f,
                ALLEGRO_ALIGN_CENTER, num);
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    // 1. Inicialización de Allegro 5 y complementos
    if (!al_init()) return -1;
    al_install_mouse();
    al_install_keyboard();
    al_init_primitives_addon();
    al_init_image_addon();
    al_init_font_addon();
    al_init_ttf_addon();

    // Carga de imagen de fondo y sonidos
    ALLEGRO_BITMAP* imagenFondo = al_load_bitmap("fondo2.jpg");
    ALLEGRO_SAMPLE* sonidoStomp = nullptr;
    ALLEGRO_SAMPLE* sonidoVictoria = nullptr;
    if (al_install_audio() && al_init_acodec_addon()) {
        al_reserve_samples(4);
        sonidoStomp = al_load_sample("smb_stomp.wav");
        sonidoVictoria = al_load_sample("smb_world_clear.wav");
    }

    const int ANCHO = 900;
    const int ALTO = 620;
    ALLEGRO_DISPLAY* ventana = al_create_display(ANCHO, ALTO);
    if (!ventana) return -1;
    al_set_window_title(ventana, "8-Puzzle - Estructuras de Datos II");

    ALLEGRO_EVENT_QUEUE* colaEventos = al_create_event_queue();
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);

    ALLEGRO_FONT* fuente = al_create_builtin_font();
    ALLEGRO_FONT* fuenteTitulo = al_load_ttf_font("arial.ttf", 28, 0);
    if (!fuenteTitulo) fuenteTitulo = fuente;

    al_register_event_source(colaEventos, al_get_display_event_source(ventana));
    al_register_event_source(colaEventos, al_get_mouse_event_source());
    al_register_event_source(colaEventos, al_get_keyboard_event_source());
    al_register_event_source(colaEventos, al_get_timer_event_source(timer));

    // 2. Variables de estado del juego (sin variables globales)
    Pantalla pantallaActual = PANTALLA_MENU;
    Pantalla modoDestino = PANTALLA_MANUAL;
    const char* ARCHIVO_RECORDS = "puntuaciones.txt";
    int nivelActual = 1;

    Manhattan heuristicaManhattan;
    Hamming heuristicaHamming;
    Heuristica* heuristicaActiva = &heuristicaManhattan;
    Solucion resolvedor(heuristicaActiva);

    Estado tableroMeta;
    Estado tableroActual;
    configurarNivel(nivelActual, tableroMeta, tableroActual);

    std::string aliasJugador = "JUGADOR1";
    int movimientosRealizados = 0;
    std::string mensajeEstado = "Selecciona una opcion del menu";
    bool juegoGanado = false;

    Estado tableroInicioInteligente = Estado::aleatorio(tableroMeta, 20);
    Estado tableroMetaInteligente = tableroMeta;
    Pila<int> caminoSolucion;
    bool animandoSolucion = false;
    int contadorFramesAnim = 0;
    int celdaEditando = -1;
    bool editandoInicio = true;

    Lista_Ligada<RegistroJugador> listaRecords;
    ArbolAVL<std::string, int> indiceJugadores;

    bool ejecutando = true;
    bool redibujar = true;
    al_start_timer(timer);

    // 3. Bucle principal de eventos
    while (ejecutando) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(colaEventos, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            ejecutando = false;
        }
        else if (ev.type == ALLEGRO_EVENT_TIMER) {
            redibujar = true;

            if (pantallaActual == PANTALLA_INTELIGENTE && animandoSolucion) {
                contadorFramesAnim++;
                if (contadorFramesAnim >= 30) {
                    contadorFramesAnim = 0;
                    int direccionSiguiente = -1;
                    if (caminoSolucion.desapilar(direccionSiguiente)) {
                        tableroInicioInteligente.moverVacio(direccionSiguiente);
                        if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    }
                    else {
                        animandoSolucion = false;
                        if (sonidoVictoria) al_play_sample(sonidoVictoria, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                        mensajeEstado = "Solucion completada paso a paso.";
                    }
                }
            }
        }
        else if (ev.type == ALLEGRO_EVENT_KEY_CHAR && pantallaActual == PANTALLA_ALIAS) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_BACKSPACE && !aliasJugador.empty()) {
                if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                aliasJugador.pop_back();
            }
            else if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER && !aliasJugador.empty()) {
                if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                pantallaActual = modoDestino;
                if (modoDestino == PANTALLA_MANUAL) {
                    configurarNivel(nivelActual, tableroMeta, tableroActual);
                    movimientosRealizados = 0;
                    juegoGanado = false;
                    mensajeEstado = (nivelActual == 1)
                        ? "Nivel 1: Ordena del 1 al 8 en filas."
                        : "Nivel 2: Ordena del 1 al 8 en espiral (0 al centro).";
                }
                else {
                    configurarNivel(nivelActual, tableroMetaInteligente, tableroInicioInteligente);
                    animandoSolucion = false;
                    caminoSolucion.vaciar();
                    mensajeEstado = "Configura Inicio y Meta o presiona Resolver A*.";
                }
            }
            else if (ev.keyboard.unichar >= 32 && ev.keyboard.unichar <= 126 &&
                ev.keyboard.unichar != '|' && aliasJugador.size() < 12) {
                if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                aliasJugador.push_back(static_cast<char>(toupper(ev.keyboard.unichar)));
            }
        }
        else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev.mouse.button == 1) {
            int mx = ev.mouse.x;
            int my = ev.mouse.y;

            // --- MENÚ PRINCIPAL ---
            if (pantallaActual == PANTALLA_MENU) {
                if (clicEnRect(mx, my, 300, 160, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    modoDestino = PANTALLA_MANUAL;
                    pantallaActual = PANTALLA_ALIAS;
                }
                else if (clicEnRect(mx, my, 300, 225, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    modoDestino = PANTALLA_INTELIGENTE;
                    pantallaActual = PANTALLA_ALIAS;
                }
                else if (clicEnRect(mx, my, 300, 290, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    nivelActual = (nivelActual == 1) ? 2 : 1;
                    configurarNivel(nivelActual, tableroMeta, tableroActual);
                }
                else if (clicEnRect(mx, my, 300, 355, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    cargarRecords(ARCHIVO_RECORDS, listaRecords);
                    pantallaActual = PANTALLA_RECORDS;
                }
                else if (clicEnRect(mx, my, 300, 420, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    ejecutando = false;
                }
            }
            // --- PANTALLA INGRESO DE ALIAS ---
            else if (pantallaActual == PANTALLA_ALIAS) {
                if (clicEnRect(mx, my, 330, 340, 240, 50) && !aliasJugador.empty()) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    pantallaActual = modoDestino;
                    if (modoDestino == PANTALLA_MANUAL) {
                        configurarNivel(nivelActual, tableroMeta, tableroActual);
                        movimientosRealizados = 0;
                        juegoGanado = false;
                    }
                    else {
                        configurarNivel(nivelActual, tableroMetaInteligente, tableroInicioInteligente);
                        animandoSolucion = false;
                        caminoSolucion.vaciar();
                    }
                }
                else if (clicEnRect(mx, my, 330, 410, 240, 45)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    pantallaActual = PANTALLA_MENU;
                }
            }
            // --- MODO MANUAL ---
            else if (pantallaActual == PANTALLA_MANUAL) {
                if (!juegoGanado && clicEnRect(mx, my, 80, 120, 360, 360)) {
                    int col = (mx - 80) / 120;
                    int fila = (my - 120) / 120;
                    int indice = fila * 3 + col;

                    if (tableroActual.moverFicha(indice)) {
                        movimientosRealizados++;
                        if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);

                        if (tableroActual.esIgual(tableroMeta)) {
                            juegoGanado = true;
                            if (sonidoVictoria) al_play_sample(sonidoVictoria, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                            int basePuntos = (movimientosRealizados < 100) ? (1000 - movimientosRealizados * 10) : 100;
                            int puntos = (nivelActual == 2) ? (basePuntos + 500) : basePuntos;
                            guardarPuntuacion(ARCHIVO_RECORDS, aliasJugador, puntos);
                            mensajeEstado = "GANASTE! Puntos guardados: " + std::to_string(puntos);
                        }
                        else {
                            mensajeEstado = "Movimiento valido.";
                        }
                    }
                    else {
                        mensajeEstado = "Ficha invalida: debe estar junto al espacio vacio.";
                    }
                }
                else if (clicEnRect(mx, my, 520, 140, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    configurarNivel(nivelActual, tableroMeta, tableroActual);
                    movimientosRealizados = 0;
                    juegoGanado = false;
                    mensajeEstado = "Nuevo tablero aleatorio generado.";
                }
                else if (clicEnRect(mx, my, 520, 210, 300, 50) && !juegoGanado) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    int dirSugerida = resolvedor.sugMovi(tableroActual, tableroMeta);
                    const char* nombresDir[4] = { "ARRIBA", "ABAJO", "IZQUIERDA", "DERECHA" };
                    if (dirSugerida >= 0 && dirSugerida <= 3) {
                        mensajeEstado = std::string("Sugerencia A*: mover hueco ") + nombresDir[dirSugerida];
                    }
                    else {
                        mensajeEstado = "No se pudo calcular sugerencia.";
                    }
                }
                else if (clicEnRect(mx, my, 520, 280, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    heuristicaActiva = (heuristicaActiva == &heuristicaManhattan)
                        ? static_cast<Heuristica*>(&heuristicaHamming)
                        : static_cast<Heuristica*>(&heuristicaManhattan);
                    resolvedor.cambiarHeuristica(heuristicaActiva);
                    mensajeEstado = std::string("Heuristica: ") + heuristicaActiva->nombre();
                }
                else if (clicEnRect(mx, my, 520, 350, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    nivelActual = (nivelActual == 1) ? 2 : 1;
                    configurarNivel(nivelActual, tableroMeta, tableroActual);
                    movimientosRealizados = 0;
                    juegoGanado = false;
                    mensajeEstado = (nivelActual == 1)
                        ? "Nivel 1: Meta lineal [1..8, 0]"
                        : "Nivel 2: Meta espiral [1,2,3,8,0,4,7,6,5]";
                }
                else if (clicEnRect(mx, my, 520, 420, 300, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    pantallaActual = PANTALLA_MENU;
                }
            }
            // --- MODO INTELIGENTE ---
            else if (pantallaActual == PANTALLA_INTELIGENTE && !animandoSolucion) {
                if (clicEnRect(mx, my, 60, 130, 270, 270)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    int idx = ((my - 130) / 90) * 3 + ((mx - 60) / 90);
                    if (!editandoInicio || celdaEditando == -1) {
                        editandoInicio = true;
                        celdaEditando = idx;
                    }
                    else {
                        tableroInicioInteligente.intercambiarCeldas(celdaEditando, idx);
                        celdaEditando = -1;
                    }
                }
                else if (clicEnRect(mx, my, 370, 130, 270, 270)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    int idx = ((my - 130) / 90) * 3 + ((mx - 370) / 90);
                    if (editandoInicio || celdaEditando == -1) {
                        editandoInicio = false;
                        celdaEditando = idx;
                    }
                    else {
                        tableroMetaInteligente.intercambiarCeldas(celdaEditando, idx);
                        celdaEditando = -1;
                    }
                }
                else if (clicEnRect(mx, my, 670, 140, 190, 45)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    int pasos = (nivelActual == 1) ? 20 : 40;
                    tableroInicioInteligente = Estado::aleatorio(tableroMetaInteligente, pasos);
                    celdaEditando = -1;
                    mensajeEstado = "Inicio aleatorio listo.";
                }
                else if (clicEnRect(mx, my, 670, 205, 190, 45)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    celdaEditando = -1;
                    if (!tableroInicioInteligente.esAlcanzable(tableroMetaInteligente)) {
                        mensajeEstado = "ERROR: Configuracion sin solucion (paridad distinta).";
                    }
                    else {
                        caminoSolucion.vaciar();
                        if (resolvedor.resolver(tableroInicioInteligente, tableroMetaInteligente, caminoSolucion, 200000)) {
                            animandoSolucion = true;
                            contadorFramesAnim = 0;
                            mensajeEstado = "Solucion encontrada en " + std::to_string(caminoSolucion.tamano()) + " pasos.";
                        }
                        else {
                            mensajeEstado = "Limite de nodos alcanzado sin encontrar ruta.";
                        }
                    }
                }
                else if (clicEnRect(mx, my, 670, 420, 190, 45)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    pantallaActual = PANTALLA_MENU;
                }
            }
            // --- PANTALLA DE RÉCORDS ---
            else if (pantallaActual == PANTALLA_RECORDS) {
                if (clicEnRect(mx, my, 330, 510, 240, 50)) {
                    if (sonidoStomp) al_play_sample(sonidoStomp, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    pantallaActual = PANTALLA_MENU;
                }
            }
        }

        // 4. Renderizado en pantalla (Estética Gris con Marcos Negros)
        if (redibujar && al_is_event_queue_empty(colaEventos)) {
            redibujar = false;
            al_clear_to_color(al_map_rgb(220, 220, 220));

            // Dibujar fondo2.jpg con velo gris claro para conservar el contraste negro
            if (imagenFondo) {
                al_draw_scaled_bitmap(imagenFondo,
                    0, 0, al_get_bitmap_width(imagenFondo), al_get_bitmap_height(imagenFondo),
                    0, 0, ANCHO, ALTO, 0);
              
            }

            // Marco exterior negro de la ventana
            al_draw_rectangle(8, 8, ANCHO - 8, ALTO - 8, al_map_rgb(0, 0, 0), 3.0f);

            if (pantallaActual == PANTALLA_MENU) {
                // Caja gris con marco negro para el título
                al_draw_filled_rectangle(180, 55, ANCHO - 180, 120, al_map_rgb(195, 195, 195));
                al_draw_rectangle(180, 55, ANCHO - 180, 120, al_map_rgb(0, 0, 0), 2.5f);
                al_draw_text(fuenteTitulo, al_map_rgb(0, 0, 0), ANCHO / 2.0f, 75,
                    ALLEGRO_ALIGN_CENTER, "JUEGO 8-PUZZLE (ALGORITMO A*)");

                dibujarBotonGris(fuente, 300, 160, 300, 50, "1. Modo Manual");
                dibujarBotonGris(fuente, 300, 225, 300, 50, "2. Modo Inteligente (A*)");
                const char* textoNivel = (nivelActual == 1)
                    ? "Nivel: 1 (Clasico Lineal)"
                    : "Nivel: 2 (Experto Espiral)";
                dibujarBotonGris(fuente, 300, 290, 300, 50, textoNivel);
                dibujarBotonGris(fuente, 300, 355, 300, 50, "3. Tabla de Puntuaciones");
                dibujarBotonGris(fuente, 300, 420, 300, 50, "4. Salir");
            }
            else if (pantallaActual == PANTALLA_ALIAS) {
                al_draw_text(fuenteTitulo, al_map_rgb(0, 0, 0), ANCHO / 2.0f, 140,
                    ALLEGRO_ALIGN_CENTER, "INGRESA TU ALIAS DE JUGADOR:");
                al_draw_filled_rectangle(280, 220, 620, 280, al_map_rgb(245, 245, 245));
                al_draw_rectangle(280, 220, 620, 280, al_map_rgb(0, 0, 0), 2.5f);
                al_draw_text(fuenteTitulo, al_map_rgb(0, 0, 0), ANCHO / 2.0f, 235,
                    ALLEGRO_ALIGN_CENTER, aliasJugador.c_str());

                dibujarBotonGris(fuente, 330, 340, 240, 50, "Continuar");
                dibujarBotonGris(fuente, 330, 410, 240, 45, "Volver");
            }
            else if (pantallaActual == PANTALLA_MANUAL) {
                al_draw_textf(fuente, al_map_rgb(0, 0, 0), 80, 40, 0,
                    "MODO MANUAL | Nivel: %d | Jugador: %s | Movimientos: %d",
                    nivelActual, aliasJugador.c_str(), movimientosRealizados);
                al_draw_text(fuente, al_map_rgb(30, 30, 30), 80, 75, 0, mensajeEstado.c_str());

                dibujarTableroGris(fuenteTitulo, tableroActual, 80, 120, 120);

                al_draw_text(fuente, al_map_rgb(0, 0, 0), 80, 495, 0,
                    (nivelActual == 1) ? "Meta Nivel 1: 1-2-3 / 4-5-6 / 7-8-0" : "Meta Nivel 2 (Espiral): 1-2-3 / 8-0-4 / 7-6-5");

                dibujarBotonGris(fuente, 520, 140, 300, 50, "Nuevo Juego Aleatorio");
                dibujarBotonGris(fuente, 520, 210, 300, 50, "Sugerir Movimiento (A*)");
                dibujarBotonGris(fuente, 520, 280, 300, 50, "Cambiar Heuristica");
                const char* btnNivelManual = (nivelActual == 1) ? "Cambiar a Nivel 2" : "Cambiar a Nivel 1";
                dibujarBotonGris(fuente, 520, 350, 300, 50, btnNivelManual);
                dibujarBotonGris(fuente, 520, 420, 300, 50, "Menu Principal");
            }
            else if (pantallaActual == PANTALLA_INTELIGENTE) {
                al_draw_textf(fuente, al_map_rgb(0, 0, 0), 60, 40, 0,
                    "MODO INTELIGENTE (Nivel %d) - Clic en 2 fichas para intercambiarlas", nivelActual);
                al_draw_text(fuente, al_map_rgb(30, 30, 30), 60, 70, 0, mensajeEstado.c_str());

                al_draw_text(fuente, al_map_rgb(0, 0, 0), 195, 105, ALLEGRO_ALIGN_CENTER, "TABLERO INICIO");
                dibujarTableroGris(fuenteTitulo, tableroInicioInteligente, 60, 130, 90,
                    editandoInicio ? celdaEditando : -1);

                al_draw_text(fuente, al_map_rgb(0, 0, 0), 505, 105, ALLEGRO_ALIGN_CENTER, "TABLERO META");
                dibujarTableroGris(fuenteTitulo, tableroMetaInteligente, 370, 130, 90,
                    !editandoInicio ? celdaEditando : -1);

                dibujarBotonGris(fuente, 670, 140, 190, 45, "Aleatorizar Inicio");
                dibujarBotonGris(fuente, 670, 205, 190, 45, "Resolver con A*");
                dibujarBotonGris(fuente, 670, 420, 190, 45, "Menu Principal");
            }
            else if (pantallaActual == PANTALLA_RECORDS) {
                al_draw_text(fuenteTitulo, al_map_rgb(0, 0, 0), ANCHO / 2.0f, 50,
                    ALLEGRO_ALIGN_CENTER, "TOP JUGADORES (MAYOR A MENOR)");

                // Recuadro gris con marco negro para la tabla de puntuaciones
                al_draw_filled_rectangle(170, 105, 730, 485, al_map_rgb(205, 205, 205));
                al_draw_rectangle(170, 105, 730, 485, al_map_rgb(0, 0, 0), 2.5f);

                al_draw_text(fuente, al_map_rgb(0, 0, 0), 200, 120, 0, "POS   ALIAS           PUNTOS      FECHA");
                al_draw_line(180, 142, 720, 142, al_map_rgb(0, 0, 0), 2.0f);

                int maxMostrar = (listaRecords.tamano() < 10) ? listaRecords.tamano() : 10;
                for (int i = 0; i < maxMostrar; i++) {
                    const RegistroJugador& r = listaRecords.obtener(i);
                    al_draw_textf(fuente, al_map_rgb(0, 0, 0), 200, 155 + i * 32, 0,
                        "#%-4d %-15s %-11d %s",
                        i + 1, r.alias.c_str(), r.puntos, r.fecha.c_str());
                }

                dibujarBotonGris(fuente, 330, 510, 240, 50, "Volver al Menu");
            }

            al_flip_display();
        }
    }

    // 5. Liberación de recursos de Allegro
    if (imagenFondo) al_destroy_bitmap(imagenFondo);
    if (sonidoStomp) al_destroy_sample(sonidoStomp);
    if (sonidoVictoria) al_destroy_sample(sonidoVictoria);
    if (fuenteTitulo != fuente) al_destroy_font(fuenteTitulo);
    al_destroy_font(fuente);
    al_destroy_timer(timer);
    al_destroy_event_queue(colaEventos);
    al_destroy_display(ventana);

    return 0;
}