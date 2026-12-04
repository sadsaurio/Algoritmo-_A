#pragma once
#include <string>
class Menu {
private:
    GestorPuntuaciones gestor;
    Manhattan manhattan;
    AEstrella solucionador;
    int leerEntero(const std::string& pregunta, int minimo, int maximo);
    std::string leerAlias();
    void jugarManual();
    void jugarInteligente();
public:
    Menu();
    void ejecutar();
};