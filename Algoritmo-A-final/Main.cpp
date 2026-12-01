#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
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

// Estados de navegación del programa (Menús y modos de juego)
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

// Función comparadora para ordenar la Lista Ligada de mayor a menor puntuación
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

    // Se transfieren los registros para verificar si el alias ya existe y acumular puntos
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

// Dibuja un botón rectangular con texto centrado
void dibujarBoton(ALLEGRO_FONT* fuente, float x, float y, float w, float h,
    ALLEGRO_COLOR colorFondo, const char* texto) {
    al_draw_filled_rounded_rectangle(x, y, x + w, y + h, 8, 8, colorFondo);
    al_draw_rounded_rectangle(x, y, x + w, y + h, 8, 8, al_map_rgb(255, 255, 255), 2);
    al_draw_text(fuente, al_map_rgb(255, 255, 255), x + w / 2.0f,
        y + (h - al_get_font_line_height(fuente)) / 2.0f,
        ALLEGRO_ALIGN_CENTER, texto);
}

// Verifica si el clic (mx, my) cayó dentro de un rectángulo
bool clicEnRect(int mx, int my, float x, float y, float w, float h) {
    return (mx >= x && mx <= x + w && my >= y && my <= y + h);
}

// Dibuja la cuadrícula de 3x3 del 8-puzzle
void dibujarTablero(ALLEGRO_FONT* fuenteGrande, const Estado& tablero,
    float origenX, float origenY, float tamCelda, int celdaSeleccionada = -1) {
    for (int i = 0; i < 9; i++) {
        int fila = i / 3;
        int col = i % 3;
        float x = origenX + col * tamCelda;
        float y = origenY + fila * tamCelda;
        int valor = tablero.obtenerCelda(i);

        if (valor == 0) {
            // Espacio vacío
            al_draw_filled_rectangle(x + 3, y + 3, x + tamCelda - 3, y + tamCelda - 3, al_map_rgb(40, 44, 52));
        }
        else {
            // Ficha numerada
            ALLEGRO_COLOR colorFicha = (i == celdaSeleccionada)
                ? al_map_rgb(230, 126, 34)
                : al_map_rgb(52, 152, 219);
            al_draw_filled_rounded_rectangle(x + 4, y + 4, x + tamCelda - 4, y + tamCelda - 4, 10, 10, colorFicha);
            al_draw_rounded_rectangle(x + 4, y + 4, x + tamCelda - 4, y + tamCelda - 4, 10, 10, al_map_rgb(236, 240, 241), 2);

            char num[4];
            snprintf(num, sizeof(num), "%d", valor);
            al_draw_text(fuenteGrande, al_map_rgb(255, 255, 255),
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
    al_init_font_addon();
    al_init_ttf_addon();

    // Audio opcional (no detiene el juego si no hay tarjeta de sonido o archivo)
    ALLEGRO_SAMPLE* sonidoMover = nullptr;
    if (al_install_audio() && al_init_acodec_addon()) {
        al_reserve_samples(2);
        sonidoMover = al_load_sample("mover.wav"); // Archivo opcional en la carpeta del ejecutable
    }

    const int ANCHO = 900;
    const int ALTO = 620;
    ALLEGRO_DISPLAY* ventana = al_create_display(ANCHO, ALTO);
    if (!ventana) return -1;
    al_set_window_title(ventana, "8-Puzzle - Estructuras de Datos II (UAA)");

    ALLEGRO_EVENT_QUEUE* colaEventos = al_create_event_queue();
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0); // 60 FPS

    // Fuentes (usa fuente integrada si no encuentra archivo .ttf)
    ALLEGRO_FONT* fuente = al_create_builtin_font();
    ALLEGRO_FONT* fuenteTitulo = al_load_ttf_font("arial.ttf", 28, 0);
    if (!fuenteTitulo) fuenteTitulo = fuente;

    al_register_event_source(colaEventos, al_get_display_event_source(ventana));
    al_register_event_source(colaEventos, al_get_mouse_event_source());
    al_register_event_source(colaEventos, al_get_keyboard_event_source());
    al_register_event_source(colaEventos, al_get_timer_event_source(timer));

    // 2. Variables de estado del juego (locales a main, sin variables globales)
    Pantalla pantallaActual = PANTALLA_MENU;
    Pantalla modoDestino = PANTALLA_MANUAL;
    const char* ARCHIVO_RECORDS = "puntuaciones.txt";

    // Polimorfismo: Puntero base Heuristica apuntando a Distancia Manhattan
    Manhattan heuristicaManhattan;
    Hamming heuristicaHamming;
    Heuristica* heuristicaActiva = &heuristicaManhattan;
    Solucion resolvedor(heuristicaActiva);

    // Tablero meta estándar: 1 2 3 / 4 5 6 / 7 8 0
    int arrMeta[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 0 };
    Estado tableroMeta(arrMeta);
    Estado tableroActual = Estado::aleatorio(tableroMeta, 25);

    // Variables de jugador y partidas
    std::string aliasJugador = "JUGADOR1";
    int movimientosRealizados = 0;
    std::string mensajeEstado = "Bienvenido al 8-Puzzle";
    bool juegoGanado = false;

    // Variables para Modo Inteligente
    Estado tableroInicioInteligente = Estado::aleatorio(tableroMeta, 20);
    Estado tableroMetaInteligente = tableroMeta;
    Pila<int> caminoSolucion; // Pila LIFO para guardar la traza de movimientos
    bool animandoSolucion = false;
    int contadorFramesAnim = 0;
    int celdaEditando = -1; // Para permitir al usuario intercambiar fichas al configurar inicio/meta
    bool editandoInicio = true;

    // Lista Ligada para récords y Árbol AVL para indexar alias consultados
    Lista_Ligada<RegistroJugador> listaRecords;
    ArbolAVl<std::string, int> indiceJugadores;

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

            // Ejecución paso a paso en Modo Inteligente cada 0.5 segundos (30 frames)
            if (pantallaActual == PANTALLA_INTELIGENTE && animandoSolucion) {
                contadorFramesAnim++;
                if (contadorFramesAnim >= 30) {
                    contadorFramesAnim = 0;
                    int direccionSiguiente = -1;
                    if (caminoSolucion.desapilar(direccionSiguiente)) {
                        tableroInicioInteligente.moverVacio(direccionSiguiente);
                        if (sonidoMover) al_play_sample(sonidoMover, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);
                    }
                    else {
                        animandoSolucion = false;
                        mensajeEstado = "Solucion completada paso a paso.";
                    }
                }
            }
        }
        // Captura de teclado para ingresar el Alias del jugador
        else if (ev.type == ALLEGRO_EVENT_KEY_CHAR && pantallaActual == PANTALLA_ALIAS) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_BACKSPACE && !aliasJugador.empty()) {
                aliasJugador.pop_back();
            }
            else if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER && !aliasJugador.empty()) {
                pantallaActual = modoDestino;
                if (modoDestino == PANTALLA_MANUAL) {
                    tableroActual = Estado::aleatorio(tableroMeta, 25);
                    movimientosRealizados = 0;
                    juegoGanado = false;
                    mensajeEstado = "Haz clic en una ficha junto al hueco para moverla.";
                }
                else {
                    animandoSolucion = false;
                    caminoSolucion.vaciar();
                    mensajeEstado = "Configura Inicio y Meta o presiona Resolver A*.";
                }
            }
            else if (ev.keyboard.unichar >= 32 && ev.keyboard.unichar <= 126 &&
                ev.keyboard.unichar != '|' && aliasJugador.size() < 12) {
                aliasJugador.push_back(static_cast<char>(toupper(ev.keyboard.unichar)));
            }
        }
        // Manejo de clics del mouse según la pantalla activa
        else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev.mouse.button == 1) {
            int mx = ev.mouse.x;
            int my = ev.mouse.y;

            // --- MENÚ PRINCIPAL ---
            if (pantallaActual == PANTALLA_MENU) {
                if (clicEnRect(mx, my, 300, 180, 300, 55)) {
                    modoDestino = PANTALLA_MANUAL;
                    pantallaActual = PANTALLA_ALIAS;
                }
                else if (clicEnRect(mx, my, 300, 255, 300, 55)) {
                    modoDestino = PANTALLA_INTELIGENTE;
                    pantallaActual = PANTALLA_ALIAS;
                }
                else if (clicEnRect(mx, my, 300, 330, 300, 55)) {
                    cargarRecords(ARCHIVO_RECORDS, listaRecords);
                    pantallaActual = PANTALLA_RECORDS;
                }
                else if (clicEnRect(mx, my, 300, 405, 300, 55)) {
                    ejecutando = false;
                }
            }
            // --- PANTALLA INGRESO DE ALIAS ---
            else if (pantallaActual == PANTALLA_ALIAS) {
                if (clicEnRect(mx, my, 330, 340, 240, 50) && !aliasJugador.empty()) {
                    pantallaActual = modoDestino;
                    tableroActual = Estado::aleatorio(tableroMeta, 25);
                    movimientosRealizados = 0;
                    juegoGanado = false;
                }
                else if (clicEnRect(mx, my, 330, 410, 240, 45)) {
                    pantallaActual = PANTALLA_MENU;
                }
            }
            // --- MODO MANUAL ---
            else if (pantallaActual == PANTALLA_MANUAL) {
                // Clic dentro del tablero (x: 80..440, y: 120..480, celdas de 120x120)
                if (!juegoGanado && clicEnRect(mx, my, 80, 120, 360, 360)) {
                    int col = (mx - 80) / 120;
                    int fila = (my - 120) / 120;
                    int indice = fila * 3 + col;

                    if (tableroActual.moverFicha(indice)) {
                        movimientosRealizados++;
                        if (sonidoMover) al_play_sample(sonidoMover, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, nullptr);

                        if (tableroActual.esIgual(tableroMeta)) {
                            juegoGanado = true;
                            int puntos = (movimientosRealizados < 100) ? (1000 - movimientosRealizados * 10) : 100;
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
                // Botón: Nuevo Juego Aleatorio
                else if (clicEnRect(mx, my, 520, 140, 300, 50)) {
                    tableroActual = Estado::aleatorio(tableroMeta, 25);
                    movimientosRealizados = 0;
                    juegoGanado = false;
                    mensajeEstado = "Nuevo tablero aleatorio generado.";
                }
                // Botón: Sugerir Movimiento (A* con límite de nodos)
                else if (clicEnRect(mx, my, 520, 210, 300, 50) && !juegoGanado) {
                    int dirSugerida = resolvedor.sugMovi(tableroActual, tableroMeta);
                    const char* nombresDir[4] = { "ARRIBA", "ABAJO", "IZQUIERDA", "DERECHA" };
                    if (dirSugerida >= 0 && dirSugerida <= 3) {
                        mensajeEstado = std::string("Sugerencia A*: mover hueco ") + nombresDir[dirSugerida];
                    }
                    else {
                        mensajeEstado = "No se pudo calcular sugerencia.";
                    }
                }
                // Botón: Cambiar Heurística (Polimorfismo en tiempo de ejecución)
                else if (clicEnRect(mx, my, 520, 280, 300, 50)) {
                    if (heuristicaActiva == &heuristicaManhattan) {
                        heuristicaActiva = &heuristicaHamming;
                    }
                    else {
                        heuristicaActiva = &heuristicaManhattan;
                    }
                    resolvedor.cambiarHeuristica(heuristicaActiva);
                    mensajeEstado = std::string("Heuristica: ") + heuristicaActiva->nombre();
                }
                // Botón: Volver al Menú
                else if (clicEnRect(mx, my, 520, 420, 300, 50)) {
                    pantallaActual = PANTALLA_MENU;
                }
            }
            // --- MODO INTELIGENTE ---
            else if (pantallaActual == PANTALLA_INTELIGENTE && !animandoSolucion) {
                // Clic en tablero INICIO (x: 60..330, y: 130..400, celdas de 90x90)
                if (clicEnRect(mx, my, 60, 130, 270, 270)) {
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
                // Clic en tablero META (x: 370..640, y: 130..400, celdas de 90x90)
                else if (clicEnRect(mx, my, 370, 130, 270, 270)) {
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
                // Botón: Aleatorizar Inicio
                else if (clicEnRect(mx, my, 670, 140, 190, 45)) {
                    tableroInicioInteligente = Estado::aleatorio(tableroMetaInteligente, 20);
                    celdaEditando = -1;
                    mensajeEstado = "Inicio aleatorio listo.";
                }
                // Botón: Resolver con A*
                else if (clicEnRect(mx, my, 670, 205, 190, 45)) {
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
                // Botón: Volver al Menú
                else if (clicEnRect(mx, my, 670, 420, 190, 45)) {
                    pantallaActual = PANTALLA_MENU;
                }
            }
            // --- PANTALLA DE RÉCORDS ---
            else if (pantallaActual == PANTALLA_RECORDS) {
                if (clicEnRect(mx, my, 330, 510, 240, 50)) {
                    pantallaActual = PANTALLA_MENU;
                }
            }
        }

        // 4. Renderizado en pantalla
        if (redibujar && al_is_event_queue_empty(colaEventos)) {
            redibujar = false;
            al_clear_to_color(al_map_rgb(28, 32, 38));

            if (pantallaActual == PANTALLA_MENU) {
                al_draw_text(fuenteTitulo, al_map_rgb(241, 196, 15), ANCHO / 2.0f, 80,
                    ALLEGRO_ALIGN_CENTER, "JUEGO 8-PUZZLE (ALGORITMO A*)");
                dibujarBoton(fuente, 300, 180, 300, 55, al_map_rgb(41, 128, 185), "1. Modo Manual");
                dibujarBoton(fuente, 300, 255, 300, 55, al_map_rgb(39, 174, 96), "2. Modo Inteligente (A*)");
                dibujarBoton(fuente, 300, 330, 300, 55, al_map_rgb(142, 68, 173), "3. Tabla de Puntuaciones");
                dibujarBoton(fuente, 300, 405, 300, 55, al_map_rgb(192, 57, 43), "4. Salir");
            }
            else if (pantallaActual == PANTALLA_ALIAS) {
                al_draw_text(fuenteTitulo, al_map_rgb(255, 255, 255), ANCHO / 2.0f, 140,
                    ALLEGRO_ALIGN_CENTER, "INGRESA TU ALIAS DE JUGADOR:");
                al_draw_filled_rectangle(280, 220, 620, 280, al_map_rgb(44, 62, 80));
                al_draw_rectangle(280, 220, 620, 280, al_map_rgb(241, 196, 15), 2);
                al_draw_text(fuenteTitulo, al_map_rgb(241, 196, 15), ANCHO / 2.0f, 235,
                    ALLEGRO_ALIGN_CENTER, aliasJugador.c_str());

                dibujarBoton(fuente, 330, 340, 240, 50, al_map_rgb(39, 174, 96), "Continuar");
                dibujarBoton(fuente, 330, 410, 240, 45, al_map_rgb(127, 140, 141), "Volver");
            }
            else if (pantallaActual == PANTALLA_MANUAL) {
                al_draw_textf(fuente, al_map_rgb(255, 255, 255), 80, 40, 0,
                    "MODO MANUAL | Jugador: %s | Movimientos: %d",
                    aliasJugador.c_str(), movimientosRealizados);
                al_draw_text(fuente, al_map_rgb(241, 196, 15), 80, 75, 0, mensajeEstado.c_str());

                dibujarTablero(fuenteTitulo, tableroActual, 80, 120, 120);

                dibujarBoton(fuente, 520, 140, 300, 50, al_map_rgb(41, 128, 185), "Nuevo Juego Aleatorio");
                dibujarBoton(fuente, 520, 210, 300, 50, al_map_rgb(211, 84, 0), "Sugerir Movimiento (A*)");
                dibujarBoton(fuente, 520, 280, 300, 50, al_map_rgb(142, 68, 173), "Cambiar Heuristica");
                dibujarBoton(fuente, 520, 420, 300, 50, al_map_rgb(127, 140, 141), "Menu Principal");
            }
            else if (pantallaActual == PANTALLA_INTELIGENTE) {
                al_draw_text(fuente, al_map_rgb(255, 255, 255), 60, 40, 0,
                    "MODO INTELIGENTE (Haz clic en 2 fichas de un tablero para intercambiarlas)");
                al_draw_text(fuente, al_map_rgb(241, 196, 15), 60, 70, 0, mensajeEstado.c_str());

                al_draw_text(fuente, al_map_rgb(200, 200, 200), 195, 105, ALLEGRO_ALIGN_CENTER, "TABLERO INICIO");
                dibujarTablero(fuenteTitulo, tableroInicioInteligente, 60, 130, 90,
                    editandoInicio ? celdaEditando : -1);

                al_draw_text(fuente, al_map_rgb(200, 200, 200), 505, 105, ALLEGRO_ALIGN_CENTER, "TABLERO META");
                dibujarTablero(fuenteTitulo, tableroMetaInteligente, 370, 130, 90,
                    !editandoInicio ? celdaEditando : -1);

                dibujarBoton(fuente, 670, 140, 190, 45, al_map_rgb(41, 128, 185), "Aleatorizar Inicio");
                dibujarBoton(fuente, 670, 205, 190, 45, al_map_rgb(39, 174, 96), "Resolver con A*");
                dibujarBoton(fuente, 670, 420, 190, 45, al_map_rgb(127, 140, 141), "Menu Principal");
            }
            else if (pantallaActual == PANTALLA_RECORDS) {
                al_draw_text(fuenteTitulo, al_map_rgb(241, 196, 15), ANCHO / 2.0f, 50,
                    ALLEGRO_ALIGN_CENTER, "TOP JUGADORES (MAYOR A MENOR)");

                al_draw_text(fuente, al_map_rgb(180, 180, 180), 200, 120, 0, "POS   ALIAS           PUNTOS      FECHA");
                int maxMostrar = (listaRecords.tamano() < 10) ? listaRecords.tamano() : 10;
                for (int i = 0; i < maxMostrar; i++) {
                    const RegistroJugador& r = listaRecords.obtener(i);
                    al_draw_textf(fuente, al_map_rgb(255, 255, 255), 200, 155 + i * 32, 0,
                        "#%-4d %-15s %-11d %s",
                        i + 1, r.alias.c_str(), r.puntos, r.fecha.c_str());
                }

                dibujarBoton(fuente, 330, 510, 240, 50, al_map_rgb(127, 140, 141), "Volver al Menu");
            }

            al_flip_display();
        }
    }

    // 5. Liberación de recursos de Allegro
    if (sonidoMover) al_destroy_sample(sonidoMover);
    if (fuenteTitulo != fuente) al_destroy_font(fuenteTitulo);
    al_destroy_font(fuente);
    al_destroy_timer(timer);
    al_destroy_event_queue(colaEventos);
    al_destroy_display(ventana);

    return 0;
}