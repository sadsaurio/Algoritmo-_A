#pragma once
#include <algorithm>

// Arbol AVL auto-balanceado para mantener datos ordenados por clave
template <typename K, typename V>
class ArbolAVL {
private:
    struct Nodo {
        K clave;
        V valor;
        Nodo* izq;
        Nodo* der;
        int alt;
        Nodo(const K& k, const V& v) : clave(k), valor(v), izq(nullptr), der(nullptr), alt(1) {}
    };
    Nodo* raiz;
    int cantidad;

    static int altura(const Nodo* n) { return n ? n->alt : 0; }
    static int factorEquilibrio(const Nodo* n) { return n ? altura(n->der) - altura(n->izq) : 0; }
    static void actualizarAlt(Nodo* n) { n->alt = 1 + std::max(altura(n->izq), altura(n->der)); }

    static Nodo* rotarIzq(Nodo* x) {
        Nodo* y = x->der;
        x->der = y->izq;
        y->izq = x;
        actualizarAlt(x);
        actualizarAlt(y);
        return y;
    }

    static Nodo* rotarDer(Nodo* y) {
        Nodo* x = y->izq;
        y->izq = x->der;
        x->der = y;
        actualizarAlt(y);
        actualizarAlt(x);
        return x;
    }

    static Nodo* equilibrar(Nodo* n) {
        actualizarAlt(n);
        int b = factorEquilibrio(n);
        if (b > 1) {
            if (factorEquilibrio(n->der) < 0) n->der = rotarDer(n->der);
            return rotarIzq(n);
        }
        if (b < -1) {
            if (factorEquilibrio(n->izq) > 0) n->izq = rotarIzq(n->izq);
            return rotarDer(n);
        }
        return n;
    }

    Nodo* insertarNodo(Nodo* n, const K& clave, const V& valor) {
        if (n == nullptr) {
            cantidad++;
            return new Nodo(clave, valor);
        }
        if (clave < n->clave) n->izq = insertarNodo(n->izq, clave, valor);
        else if (n->clave < clave) n->der = insertarNodo(n->der, clave, valor);
        else {
            n->valor = valor;
            return n;
        }
        return equilibrar(n);
    }

    static Nodo* menorNodo(Nodo* n) {
        while (n->izq != nullptr) n = n->izq;
        return n;
    }

    Nodo* eliminarNodo(Nodo* n, const K& clave, bool& eliminado) {
        if (n == nullptr) return nullptr;
        if (clave < n->clave) n->izq = eliminarNodo(n->izq, clave, eliminado);
        else if (n->clave < clave) n->der = eliminarNodo(n->der, clave, eliminado);
        else {
            eliminado = true;
            if (n->izq == nullptr || n->der == nullptr) {
                Nodo* hijo = n->izq ? n->izq : n->der;
                delete n;
                return hijo;
            }
            Nodo* sucesor = menorNodo(n->der);
            n->clave = sucesor->clave;
            n->valor = sucesor->valor;
            bool ignorado = false;
            n->der = eliminarNodo(n->der, sucesor->clave, ignorado);
        }
        return equilibrar(n);
    }

    static void destruir(Nodo* n) {
        if (n == nullptr) return;
        destruir(n->izq);
        destruir(n->der);
        delete n;
    }

    template <typename F>
    static void recorrerInorden(const Nodo* n, F& funcion) {
        if (n == nullptr) return;
        recorrerInorden(n->izq, funcion);
        funcion(n->clave, n->valor);
        recorrerInorden(n->der, funcion);
    }

    static bool nodoEquilibrado(const Nodo* n) {
        if (n == nullptr) return true;
        int b = factorEquilibrio(n);
        return b >= -1 && b <= 1 && nodoEquilibrado(n->izq) && nodoEquilibrado(n->der);
    }

public:
    ArbolAVL() : raiz(nullptr), cantidad(0) {}
    ~ArbolAVL() { destruir(raiz); }
    ArbolAVL(const ArbolAVL&) = delete;
    ArbolAVL& operator=(const ArbolAVL&) = delete;

    void insertar(const K& clave, const V& valor) { raiz = insertarNodo(raiz, clave, valor); }

    V* buscar(const K& clave) {
        Nodo* actual = raiz;
        while (actual != nullptr) {
            if (clave < actual->clave) actual = actual->izq;
            else if (actual->clave < clave) actual = actual->der;
            else return &actual->valor;
        }
        return nullptr;
    }

    bool eliminar(const K& clave) {
        bool eliminado = false;
        raiz = eliminarNodo(raiz, clave, eliminado);
        if (eliminado) cantidad--;
        return eliminado;
    }

    template <typename F>
    void paraCadaInorden(F funcion) const { recorrerInorden(raiz, funcion); }

    int tamano() const { return cantidad; }
    int alturaArbol() const { return altura(raiz); }
    bool estaEquilibrado() const { return nodoEquilibrado(raiz); }
};