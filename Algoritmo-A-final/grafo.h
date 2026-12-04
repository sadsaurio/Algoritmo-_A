#pragma once
struct Arista{
	int destino;
	int peso;
	int etiqueta;
};
class Grafo {
private:
	ArregloDinamico<ListaLigada<Arista>*> adyacencia;
	int numAristas;
	void profundidadRecurciva(int vertice, ArregloDinamico<char>& visitado, ArregloDinamico<int>& orden, ArregloDinamico<int>& padres) const;
	static void inicializar(ArregloDinamico<int>& arreglo, int tam, int valor);
public:
	static const int INFINITO = 1000000000;
	Grafo();
	~Grafo();
	Grafo(const Grafo&) = delete;
	Grafo& operator=(const Grafo&) = delete;
	int agregarVertice();
	void agregarArista(int origen, int destino, int peso = 1, int etiqueta = 0, bool dirigida = true);
	int numeroVetices()const {
		return adyacencia.tam();
	}
	int numeroAristas()const {
		return numAristas;
	}
	const ListaLigada<Arista>& vecinos(int vertice) const;
	void amplitud(int origen, ArregloDinamico<int>& orden, ArregloDinamico<int>& padres) const;
	void profundidad(int origen, ArregloDinamico<int>& orden, ArregloDinamico<int>& padres)const;
	void dijkstra(int origen, ArregloDinamico<int>& distancias, ArregloDinamico<int>& previo)const;
	static bool reconstruirCamino(const ArregloDinamico<int>& padres, int destino, Pila<int>& camino);
};