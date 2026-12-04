#pragma once
#include <utility>
/*se usa para ordenar el ranking de jugadores de mayor a menor*/
template <typename T>
void hundirElemento(ArregloDinamico<T>& arreglo, int n, int i, bool (*antes)(const T&, const T&)) {
    while (true) {
        int mayor = i, izq = 2 * i + 1, der = 2 * i + 2;
        if (izq < n && antes(arreglo[mayor], arreglo[izq])) {
            mayor = izq;
        }
        if (der < n && antes(arreglo[mayor], arreglo[der])) {
            mayor = der;
        }
        if (mayor == i) return;
        std::swap(arreglo[i], arreglo[mayor]);
        i = mayor;
    }
}
template <typename T>
void heapSort(ArregloDinamico<T>& arreglo, bool (*antes)(const T&, const T&)) {
    int n = arreglo.tamano();
    for (int i = n / 2 - 1; i >= 0; i--) {
        hundirElemento(arreglo, n, i, antes);
    }
    for (int fin = n - 1; fin > 0; fin--) {
        std::swap(arreglo[0], arreglo[fin]);
        hundirElemento(arreglo, fin, 0, antes);
    }
}