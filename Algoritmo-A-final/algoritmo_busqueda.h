#pragma once
#include <string>
struct NodoBusqueda{
	Estado estado;
	int g;
	int padre;
	int movimiento;
};
class AlgoritmoBusqueda {
protected:
	int nodosExpandios;
	static void reconstruirCamino(const ArregloDinamico<NodoBusqueda>& nodos, int indiceMeta, Pila<int>& camino);
public:
	AlgoritmoBusqueda():nodosExpandios(0){}
	virtual ~AlgoritmoBusqueda(){}
	virtual bool resolver(const Estado& inicio, const Estado& meta, Pila<int>& camino, int limiteNodos = 1000000) = 0;
	virtual std::string nombre() const = 0;
	virtual bool esOptimo()const = 0;
	int obtenerNodosExpandidos()const {
		return nodosExpandios;
	}
	int sugerirMovimiento(const Estado& actual, const Estado& meta);
};