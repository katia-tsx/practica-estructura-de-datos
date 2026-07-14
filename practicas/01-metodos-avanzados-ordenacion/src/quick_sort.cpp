// Ordenacion QUICKSORT
// Practica de Estructura de Datos
#include <iostream>
using namespace std;

void mostrarArreglo(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void intercambiar(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// Particion usando el ultimo elemento como pivote (esquema de Lomuto)
int particion(int arr[], int inicio, int fin) {
    int pivote = arr[fin];
    int i = inicio - 1;

    for (int j = inicio; j < fin; j++) {
        if (arr[j] <= pivote) {
            i++;
            intercambiar(arr[i], arr[j]);
        }
    }
    intercambiar(arr[i + 1], arr[fin]);
    return i + 1;
}

int N; // tamano total del arreglo, usado solo para mostrar trazas completas

void quickSort(int arr[], int inicio, int fin) {
    if (inicio < fin) {
        int pos = particion(arr, inicio, fin);

        cout << "Pivote colocado en indice " << pos
             << " (valor " << arr[pos] << ") -> ";
        mostrarArreglo(arr, N);

        quickSort(arr, inicio, pos - 1);
        quickSort(arr, pos + 1, fin);
    }
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 45, 78, 3};
    int n = sizeof(arr) / sizeof(arr[0]);
    N = n;

    cout << "=================================================" << endl;
    cout << "             ORDENACION QUICKSORT                 " << endl;
    cout << "=================================================" << endl;
    cout << "\nArreglo original: ";
    mostrarArreglo(arr, n);
    cout << "\nProceso de particionamiento:\n" << endl;

    quickSort(arr, 0, n - 1);

    cout << "\n=================================================" << endl;
    cout << "Arreglo final ordenado: ";
    mostrarArreglo(arr, n);
    cout << "=================================================" << endl;

    return 0;
}
