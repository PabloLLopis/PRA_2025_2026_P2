#ifndef DYV_H
#define DYV_H

#include <vector>
#include <stdexcept>
#include <cstdlib>    
#include <ctime>      
#include <algorithm>  

// -------------------------------
// BÚSQUEDA BINARIA ASCENDENTE
// -------------------------------
template <typename T>
int BusquedaBinaria(const std::vector<T>& v, int ini, int fin, const T& x) {
    if (ini > fin) return -1; 
    int medio = (ini + fin) / 2;

    if (v[medio] == x) return medio;
    else if (v[medio] > x)
        return BusquedaBinaria(v, ini, medio - 1, x);
    else
        return BusquedaBinaria(v, medio + 1, fin, x);
}

// -------------------------------
// BÚSQUEDA BINARIA DESCENDENTE
// -------------------------------
template <typename T>
int BusquedaBinaria_INV(const std::vector<T>& v, int ini, int fin, const T& x) {
    if (ini > fin) return -1;
    int medio = (ini + fin) / 2;

    if (v[medio] == x) return medio;
    else if (v[medio] < x)
        return BusquedaBinaria_INV(v, ini, medio - 1, x);
    else
        return BusquedaBinaria_INV(v, medio + 1, fin, x);
}

// -------------------------------
// QUICKSORT BÁSICO (pivote último)
// -------------------------------
template <typename T>
int Partition(std::vector<T>& v, int ini, int fin) {
    T pivot = v[fin];
    int i = ini;
    for (int j = ini; j < fin; ++j) {
        if (v[j] <= pivot) {
            std::swap(v[i], v[j]);
            ++i;
        }
    }
    std::swap(v[i], v[fin]);
    return i;
}

template <typename T>
void QuickSort(std::vector<T>& v, int ini, int fin) {
    if (ini < fin) {
        int pivot = Partition(v, ini, fin);
        QuickSort(v, ini, pivot - 1);
        QuickSort(v, pivot + 1, fin);
    }
}

// -------------------------------
// VARIANTE 1: pivote primero
// -------------------------------
template <typename T>
int Partition_First(std::vector<T>& v, int ini, int fin) {
    T pivot = v[ini];
    int i = ini + 1;
    for (int j = ini + 1; j <= fin; ++j) {
        if (v[j] < pivot) {
            std::swap(v[i], v[j]);
            ++i;
        }
    }
    std::swap(v[ini], v[i - 1]);
    return i - 1;
}

template <typename T>
void QuickSort_First(std::vector<T>& v, int ini, int fin) {
    if (ini < fin) {
        int pivot = Partition_First(v, ini, fin);
        QuickSort_First(v, ini, pivot - 1);
        QuickSort_First(v, pivot + 1, fin);
    }
}

// -------------------------------
// VARIANTE 2: pivote aleatorio
// -------------------------------
template <typename T>
int Partition_Random(std::vector<T>& v, int ini, int fin) {
    int random_index = ini + rand() % (fin - ini + 1);
    std::swap(v[random_index], v[fin]);
    return Partition(v, ini, fin);
}

template <typename T>
void QuickSort_Random(std::vector<T>& v, int ini, int fin) {
    if (ini < fin) {
        int pivot = Partition_Random(v, ini, fin);
        QuickSort_Random(v, ini, pivot - 1);
        QuickSort_Random(v, pivot + 1, fin);
    }
}

// -------------------------------
// VARIANTE 3: pivote central
// -------------------------------
template <typename T>
int Partition_Middle(std::vector<T>& v, int ini, int fin) {
    int mid = (ini + fin) / 2;
    std::swap(v[mid], v[fin]);
    return Partition(v, ini, fin);
}

template <typename T>
void QuickSort_Middle(std::vector<T>& v, int ini, int fin) {
    if (ini < fin) {
        int pivot = Partition_Middle(v, ini, fin);
        QuickSort_Middle(v, ini, pivot - 1);
        QuickSort_Middle(v, pivot + 1, fin);
    }
}

#endif // DYV_H


