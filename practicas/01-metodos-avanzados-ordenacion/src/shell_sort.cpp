// Ordenacion SHELL (Shell Sort)
// Practica de Estructura de Datos
#include <iostream>
using namespace std;

void mostrarArreglo(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void shellSort(int arr[], int n) {
    // Se inicia con un salto (gap) igual a la mitad del arreglo
    // y se reduce a la mitad en cada iteracion hasta llegar a 1
    for (int gap = n / 2; gap > 0; gap /= 2) {
        cout << "\n--- Salto (gap) = " << gap << " ---" << endl;

        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
        cout << "Arreglo tras aplicar el salto " << gap << ": ";
        mostrarArreglo(arr, n);
    }
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "=================================================" << endl;
    cout << "            ORDENACION SHELL (Shell Sort)         " << endl;
    cout << "=================================================" << endl;
    cout << "\nArreglo original: ";
    mostrarArreglo(arr, n);

    shellSort(arr, n);

    cout << "\n=================================================" << endl;
    cout << "Arreglo final ordenado: ";
    mostrarArreglo(arr, n);
    cout << "=================================================" << endl;

    return 0;
}
