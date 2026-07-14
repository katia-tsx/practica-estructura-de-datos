// Ordenacion MERGESORT
// Practica de Estructura de Datos
#include <iostream>
using namespace std;

void mostrarArreglo(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void mezclar(int arr[], int inicio, int medio, int fin) {
    int n1 = medio - inicio + 1;
    int n2 = fin - medio;

    int *izq = new int[n1];
    int *der = new int[n2];

    for (int i = 0; i < n1; i++) izq[i] = arr[inicio + i];
    for (int j = 0; j < n2; j++) der[j] = arr[medio + 1 + j];

    int i = 0, j = 0, k = inicio;

    while (i < n1 && j < n2) {
        if (izq[i] <= der[j]) arr[k++] = izq[i++];
        else arr[k++] = der[j++];
    }
    while (i < n1) arr[k++] = izq[i++];
    while (j < n2) arr[k++] = der[j++];

    delete[] izq;
    delete[] der;
}

void mergeSort(int arr[], int inicio, int fin, int N) {
    if (inicio < fin) {
        int medio = inicio + (fin - inicio) / 2;

        mergeSort(arr, inicio, medio, N);
        mergeSort(arr, medio + 1, fin, N);
        mezclar(arr, inicio, medio, fin);

        cout << "Mezcla de [" << inicio << ".." << medio << "] con ["
             << medio + 1 << ".." << fin << "] -> ";
        mostrarArreglo(arr, N);
    }
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "=================================================" << endl;
    cout << "             ORDENACION MERGESORT                 " << endl;
    cout << "=================================================" << endl;
    cout << "\nArreglo original: ";
    mostrarArreglo(arr, n);
    cout << "\nProceso de division y mezcla:\n" << endl;

    mergeSort(arr, 0, n - 1, n);

    cout << "\n=================================================" << endl;
    cout << "Arreglo final ordenado: ";
    mostrarArreglo(arr, n);
    cout << "=================================================" << endl;

    return 0;
}
