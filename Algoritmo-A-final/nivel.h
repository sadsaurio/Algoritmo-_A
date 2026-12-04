#pragma once
#include <string>
class Nivel {
public:
    virtual ~Nivel() {}
    virtual std::string nombre() const = 0;
    virtual int pasosBarajado() const = 0;
    virtual int optimoMinimo() const = 0;
    virtual int limiteMovimientos(int optimo) const = 0;
    virtual int pistasPermitidas() const = 0;
    virtual int presupuestoArbolPistas() const = 0;
    virtual int calcularPuntos(int movimientos, int optimo, int pistasUsadas) const = 0;
};
class NivelFacil : public Nivel {
public:
    std::string nombre() const override { return "Facil"; }
    int pasosBarajado() const override { return 20; }
    int optimoMinimo() const override { return 6; }
    int limiteMovimientos(int) const override { return 0; }
    int pistasPermitidas() const override { return -1; }
    int presupuestoArbolPistas() const override { return 4000; }
    int calcularPuntos(int movimientos, int optimo, int pistasUsadas) const override;
};
class NivelDificil : public Nivel {
public:
    std::string nombre() const override { return "Dificil"; }
    int pasosBarajado() const override { return 80; }
    int optimoMinimo() const override { return 16; }
    int limiteMovimientos(int optimo) const override { return optimo + 12; }
    int pistasPermitidas() const override { return 3; }
    int presupuestoArbolPistas() const override { return 300; }
    int calcularPuntos(int movimientos, int optimo, int pistasUsadas) const override;
};