#include <iostream>
#include <vector>
#include <chrono>
#include "DyV.h"

using namespace std;

int main() {
    srand(time(nullptr));

    // ----- PRUEBA BÚSQUEDA BINARIA -----
    vector<int> v1 {1, 3, 5, 7, 9, 11, 13};
    int pos = BusquedaBinaria(v1, 0, v1.size()-1, 9);
    cout << "BusquedaBinaria (9) => posicion: " << pos << endl;

    vector<int> v2 {13, 11, 9, 7, 5, 3, 1};
    pos = BusquedaBinaria_INV(v2, 0, v2.size()-1, 9);
    cout << "BusquedaBinaria_INV (9) => posicion: " << pos << endl;

    // ----- PRUEBA QUICKSORT -----
    vector<int> v3 {9, 2, 8, 4, 7, 1, 6, 3, 5};

    auto print = [&](const vector<int>& v){
        for (auto x : v) cout << x << " ";
        cout << endl;
    };

    cout << "\nVector original: ";
    print(v3);

    vector<int> vQuick = v3;
    QuickSort(vQuick, 0, vQuick.size()-1);
    cout << "QuickSort (pivote ultimo): ";
    print(vQuick);

    vector<int> vFirst = v3;
    QuickSort_First(vFirst, 0, vFirst.size()-1);
    cout << "QuickSort_First (pivote primero): ";
    print(vFirst);

    vector<int> vRand = v3;
    QuickSort_Random(vRand, 0, vRand.size()-1);
    cout << "QuickSort_Random (pivote aleatorio): ";
    print(vRand);

    vector<int> vMiddle = v3;
    QuickSort_Middle(vMiddle, 0, vMiddle.size()-1);
    cout << "QuickSort_Middle (pivote central): ";
    print(vMiddle);

    // ----- TIEMPOS DE EJECUCIÓN -----
    vector<int> grande(10000);
    for (int i = 0; i < 10000; ++i) grande[i] = rand() % 10000;

    auto medir = [&](auto sort_func, string nombre) {
        vector<int> copia = grande;
        auto start = chrono::system_clock::now();
        sort_func(copia, 0, copia.size()-1);
        auto end = chrono::system_clock::now();
        chrono::duration<float, milli> dur = end - start;
        cout << nombre << " => " << dur.count() << " ms" << endl;
    };

    cout << "\n--- MEDICIÓN DE TIEMPOS ---" << endl;
    medir(QuickSort<int>, "QuickSort (último)");
    medir(QuickSort_First<int>, "QuickSort_First (primero)");
    medir(QuickSort_Random<int>, "QuickSort_Random (aleatorio)");
    medir(QuickSort_Middle<int>, "QuickSort_Middle (central)");

    return 0;
}

