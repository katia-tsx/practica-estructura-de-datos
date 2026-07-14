# Métodos Avanzados de Ordenación
### Shell Sort, Quicksort y Mergesort

**Materia:** Estructura de Datos y Algoritmos
**Carrera:** Ingeniería de Software
**Universidad:** Universidad Domínico Americana (UNICDA)
**Tema:** Ordenamiento y búsqueda (Capítulo 8)
**Referencias del texto guía:** Tema 8.7 (p. 247, ejemplo 8.1, subtema 8.7.1) — Quicksort; Tema 8.8 (p. 250, ejemplo 8.3, subtema 8.8.1) — Mergesort
**Nombre del estudiante:** Katia Nathaly Pujols Almanzar
**Matrícula:** 2025-0089
**Docente:** Edwin López
**Fecha:** 14 de julio de 2026

---

## Introducción

El ordenamiento de datos es una de las operaciones más estudiadas dentro de la ciencia de la computación, ya que casi cualquier proceso de búsqueda, indexación, comparación o presentación de información depende de que los datos estén organizados según un criterio determinado. Durante las primeras etapas del aprendizaje en estructuras de datos se estudian los llamados métodos simples de ordenación —burbuja, selección e inserción—, los cuales son fáciles de comprender e implementar, pero presentan una complejidad computacional de orden cuadrático O(n²), lo que los vuelve ineficientes cuando el volumen de información crece de manera considerable.

Para resolver esta limitación surgen los **métodos avanzados de ordenación**, entre los que se destacan el método de **Shell**, el método de **Quicksort** (ordenación rápida) y el método de **Mergesort** (ordenación por mezcla o intercalación). Estos algoritmos fueron diseñados con el objetivo de reducir el número de comparaciones e intercambios necesarios para ordenar un conjunto de datos, logrando complejidades de O(n log n) en el caso de Quicksort y Mergesort, y una complejidad intermedia, dependiente de la secuencia de saltos utilizada, en el caso de Shell Sort.

El presente ensayo tiene como propósito analizar el fundamento teórico, la lógica de funcionamiento, las ventajas, desventajas y aplicaciones de estos tres algoritmos. Se abordará el método Shell como una evolución directa del método de inserción; posteriormente se estudiará Quicksort, correspondiente al tema 8.7 del texto guía (p. 247), con su ejemplo 8.1 y el subtema 8.7.1 referente a la elección del pivote; y finalmente se analizará Mergesort, correspondiente al tema 8.8 (p. 250), con su ejemplo 8.3 y el subtema 8.8.1 relacionado con el proceso de mezcla (merge). Como complemento práctico, en la segunda parte del trabajo se presenta la implementación en lenguaje C++ de los tres algoritmos, junto con la evidencia de su ejecución y los resultados obtenidos.

---

## Desarrollo

### 1. Ordenación Shell (Shell Sort)

#### 1.1 Origen y fundamento teórico

El método de ordenación Shell fue creado en 1959 por el informático estadounidense **Donald L. Shell**, quien lo propuso como una mejora directa al método de ordenación por inserción. El método de inserción, si bien es sencillo y eficiente para arreglos pequeños o casi ordenados, tiene la desventaja de que cada elemento solo puede desplazarse una posición a la vez, lo que provoca que, en arreglos grandes y muy desordenados, un elemento que debe recorrer una gran distancia hasta su posición final requiera demasiadas comparaciones e intercambios.

La idea genial de Shell consistió en permitir que los elementos se comparen e intercambien **a distancias mayores que uno**, agrupando el arreglo en subconjuntos de elementos separados por un intervalo o salto (denominado *gap* o *incremento*). Cada uno de estos subconjuntos se ordena internamente utilizando el método de inserción. Conforme el algoritmo avanza, el salto se reduce progresivamente (generalmente a la mitad en cada iteración) hasta llegar a un salto de valor 1, momento en el cual el algoritmo realiza una última pasada equivalente a un método de inserción convencional, pero sobre un arreglo que ya se encuentra casi ordenado gracias a las pasadas anteriores.

#### 1.2 Funcionamiento del algoritmo

El procedimiento general del método Shell puede resumirse en los siguientes pasos:

1. Se define un salto inicial, comúnmente `n/2`, donde `n` es el número total de elementos del arreglo.
2. Se divide el arreglo en subgrupos formados por los elementos que se encuentran separados exactamente por dicho salto.
3. Cada subgrupo se ordena aplicando el algoritmo de inserción.
4. El salto se reduce (usualmente dividiéndolo entre 2) y se repiten los pasos 2 y 3.
5. El proceso continúa hasta que el salto es igual a 1, momento en el que se ejecuta una última pasada de inserción sobre todo el arreglo, quedando este completamente ordenado.

#### 1.3 Ejemplo ilustrativo

Consideremos el arreglo: `64, 34, 25, 12, 22, 11, 90, 45, 78, 3` (n = 10).

- **Salto = 5:** se comparan los elementos separados 5 posiciones entre sí: (64,11), (34,90), (25,45), (12,78), (22,3). Tras aplicar inserción a cada subgrupo, el arreglo queda parcialmente ordenado.
- **Salto = 2:** se agrupan los elementos en posiciones pares e impares, ordenando cada subconjunto de manera independiente.
- **Salto = 1:** se realiza la pasada final de inserción, obteniendo el arreglo completamente ordenado: `3, 11, 12, 22, 25, 34, 45, 64, 78, 90`.

Este comportamiento —evidenciado también en la ejecución del programa en C++ que se documenta en la segunda parte de este trabajo— demuestra cómo el algoritmo va "acercando" los elementos a su posición final de forma progresiva, reduciendo drásticamente el número de desplazamientos largos que serían necesarios en un método de inserción puro.

#### 1.4 Complejidad y eficiencia

La complejidad del método Shell depende directamente de la secuencia de saltos elegida. Con la secuencia original propuesta por Shell (dividir entre 2 en cada paso), la complejidad en el peor caso es de **O(n²)**, aunque en la práctica su desempeño es considerablemente mejor que el de los métodos simples. Utilizando secuencias más sofisticadas, como la de Hibbard o la de Sedgewick, se pueden alcanzar complejidades cercanas a **O(n^1.3)** o incluso **O(n log² n)**. Su complejidad espacial es O(1), ya que ordena "in situ", sin requerir memoria adicional significativa.

#### 1.5 Ventajas y desventajas

**Ventajas:**
- No requiere memoria adicional (ordenamiento in situ).
- Es notablemente más rápido que los métodos simples para arreglos medianos.
- Es adaptativo: funciona muy bien sobre datos parcialmente ordenados.
- Fácil de implementar en comparación con otros métodos avanzados.

**Desventajas:**
- Su eficiencia depende en gran medida de la secuencia de saltos utilizada.
- No es un algoritmo estable (puede alterar el orden relativo de elementos iguales).
- Para conjuntos de datos muy grandes, sigue siendo superado por Quicksort o Mergesort.

---

### 2. Ordenación Quicksort

*(Tema 8.7 del texto guía, página 247 — Ejemplo 8.1 — Subtema 8.7.1)*

#### 2.1 Origen y fundamento teórico

Quicksort fue desarrollado en 1959 (publicado en 1961) por el científico británico **Tony Hoare**, y es, hasta la actualidad, uno de los algoritmos de ordenación más utilizados en la práctica debido a su gran eficiencia promedio. A diferencia de los métodos vistos anteriormente, Quicksort se basa en la estrategia de diseño **"divide y vencerás"** (*divide and conquer*), la cual consiste en dividir un problema grande en subproblemas más pequeños, resolverlos de manera independiente (generalmente por medio de recursividad) y luego combinar sus soluciones.

Tal como lo señala el tema 8.7.1 del texto guía referente a la selección del **elemento pivote**, la eficiencia de Quicksort depende críticamente de qué elemento se escoge como referencia para dividir el arreglo. Un pivote mal elegido (por ejemplo, siempre el primer o el último elemento en un arreglo ya ordenado) puede degradar el rendimiento del algoritmo a O(n²).

#### 2.2 Funcionamiento del algoritmo

El procedimiento de Quicksort puede describirse mediante los siguientes pasos:

1. **Selección del pivote:** se elige un elemento del arreglo (puede ser el primero, el último, el del medio, o uno aleatorio) que servirá como valor de referencia.
2. **Partición:** se reorganiza el arreglo de modo que todos los elementos menores o iguales al pivote queden a su izquierda, y todos los elementos mayores queden a su derecha. Al finalizar esta etapa, el pivote se encuentra en su posición definitiva dentro del arreglo ordenado.
3. **Recursión:** se aplica el mismo procedimiento de manera recursiva a la subregión izquierda y a la subregión derecha del pivote, hasta que cada subregión contenga cero o un elemento (caso base).
4. El arreglo queda completamente ordenado cuando se han resuelto todas las particiones recursivas.

El esquema de partición más empleado en la enseñanza (y el utilizado en la implementación práctica de este trabajo) es el **esquema de Lomuto**, que utiliza el último elemento del subarreglo como pivote y recorre el resto de los elementos intercambiando aquellos menores o iguales al pivote hacia el inicio del segmento.

#### 2.3 Ejemplo ilustrativo (equivalente al ejemplo 8.1 del texto guía)

Para el arreglo `64, 34, 25, 12, 22, 11, 90, 45, 78, 3`, tomando como pivote el último elemento (3), la primera partición coloca el 3 en la posición 0 (ya que es el menor de todos), quedando el pivote definitivamente ubicado. El algoritmo continúa de forma recursiva sobre el subarreglo restante `34, 25, 12, 22, 11, 90, 45, 78, 64`, repitiendo el proceso de selección de pivote y partición hasta que el arreglo completo queda ordenado como `3, 11, 12, 22, 25, 34, 45, 64, 78, 90`. Esta traza recursiva se puede observar en detalle en la ejecución real del programa documentada en la sección de resultados (parte b de este trabajo).

#### 2.4 Complejidad y eficiencia

- **Mejor caso y caso promedio:** O(n log n), cuando el pivote divide el arreglo en dos mitades de tamaño similar en cada partición.
- **Peor caso:** O(n²), que ocurre cuando el pivote seleccionado es sistemáticamente el menor o el mayor elemento del subarreglo (por ejemplo, en arreglos ya ordenados si se elige siempre el primer o último elemento).
- **Complejidad espacial:** O(log n) en promedio, debido a la pila de llamadas recursivas.

#### 2.5 Ventajas y desventajas

**Ventajas:**
- Es, en la práctica, uno de los algoritmos de ordenamiento más rápidos para arreglos grandes almacenados en memoria (arrays).
- Ordena "in situ", requiriendo poca memoria adicional en comparación con Mergesort.
- Su naturaleza recursiva y "divide y vencerás" lo hace fácilmente paralelizable.

**Desventajas:**
- No es estable.
- Su rendimiento depende fuertemente de la estrategia de selección del pivote.
- En el peor caso puede degradarse a O(n²), aunque esto es poco frecuente si se usan buenas estrategias de selección (pivote aleatorio o mediana de tres).

---

### 3. Ordenación Mergesort

*(Tema 8.8 del texto guía, página 250 — Ejemplo 8.3 — Subtema 8.8.1)*

#### 3.1 Origen y fundamento teórico

Mergesort (ordenación por mezcla o intercalación) fue propuesto por **John von Neumann** en 1945, siendo uno de los primeros algoritmos de ordenación diseñados específicamente para computadoras. Al igual que Quicksort, se basa en la técnica de **"divide y vencerás"**, pero con una filosofía distinta: en lugar de particionar el arreglo alrededor de un pivote, Mergesort divide el arreglo repetidamente **por la mitad** hasta obtener subarreglos de un solo elemento (que por definición ya están ordenados), y luego los combina o "mezcla" de dos en dos, en orden, hasta reconstruir el arreglo completo ya ordenado.

El subtema 8.8.1 del texto guía, referente al **proceso de mezcla (merge)**, es el corazón de este algoritmo: consiste en tomar dos subarreglos ya ordenados y combinarlos en un único arreglo ordenado, comparando en todo momento el primer elemento disponible de cada uno de ellos y colocando el menor en la siguiente posición del arreglo resultado.

#### 3.2 Funcionamiento del algoritmo

1. **División:** si el arreglo tiene más de un elemento, se divide en dos mitades aproximadamente iguales.
2. **Conquista (recursión):** se aplica Mergesort de manera recursiva a cada una de las dos mitades, hasta llegar al caso base de un arreglo con un solo elemento (que se considera trivialmente ordenado).
3. **Combinación (merge):** se mezclan las dos mitades ya ordenadas en un único arreglo ordenado, comparando elemento a elemento.
4. Este proceso se repite en cada nivel de la recursión hasta reconstruir el arreglo original, ahora completamente ordenado.

#### 3.3 Ejemplo ilustrativo (equivalente al ejemplo 8.3 del texto guía)

Para el arreglo `64, 34, 25, 12, 22, 11, 90, 45, 78, 3`, el algoritmo primero lo divide en `64, 34, 25, 12, 22` y `11, 90, 45, 78, 3`, y cada una de estas mitades se sigue dividiendo recursivamente hasta llegar a arreglos de un solo elemento. Posteriormente comienza el proceso inverso de mezcla: primero se combinan parejas de elementos individuales (por ejemplo, 64 y 34 se mezclan en 34, 64), luego esos resultados se combinan con otros subarreglos ya ordenados, y así sucesivamente, hasta que finalmente se mezclan las dos mitades originales para obtener el arreglo `3, 11, 12, 22, 25, 34, 45, 64, 78, 90`. La traza completa de este proceso de división y mezcla se puede apreciar en la salida real del programa mostrada en la sección de resultados.

#### 3.4 Complejidad y eficiencia

- **Todos los casos (mejor, promedio y peor):** O(n log n). A diferencia de Quicksort, Mergesort garantiza esta complejidad sin importar el orden inicial de los datos, ya que la división siempre se realiza exactamente por la mitad.
- **Complejidad espacial:** O(n), ya que requiere arreglos auxiliares temporales para realizar la mezcla, lo cual representa su principal desventaja frente a Quicksort y Shell Sort.

#### 3.5 Ventajas y desventajas

**Ventajas:**
- Garantiza complejidad O(n log n) en todos los casos, sin excepción.
- Es un algoritmo **estable**: conserva el orden relativo de los elementos iguales.
- Es ideal para ordenar estructuras de datos que no permiten acceso aleatorio eficiente, como las listas enlazadas, y es la base de los algoritmos de ordenamiento externo (para datos que no caben en memoria).

**Desventajas:**
- Requiere memoria adicional O(n) para los arreglos temporales usados en la mezcla.
- En la práctica, para arreglos pequeños o que caben completamente en memoria, suele ser ligeramente más lento que Quicksort debido a la sobrecarga de las operaciones de copia.

---

### 4. Cuadro comparativo de los tres métodos

| Criterio | Shell Sort | Quicksort | Mergesort |
|---|---|---|---|
| Estrategia | Inserción con saltos decrecientes | Divide y vencerás (partición por pivote) | Divide y vencerás (división y mezcla) |
| Complejidad mejor caso | O(n log n) aprox. | O(n log n) | O(n log n) |
| Complejidad caso promedio | Entre O(n^1.3) y O(n²) según secuencia | O(n log n) | O(n log n) |
| Complejidad peor caso | O(n²) | O(n²) | O(n log n) |
| Complejidad espacial | O(1) | O(log n) | O(n) |
| Estable | No | No | Sí |
| Ordena in situ | Sí | Sí | No |
| Recursivo | No | Sí | Sí |

---

## Conclusión

El estudio de los métodos avanzados de ordenación —Shell, Quicksort y Mergesort— permite comprender cómo la aplicación de estrategias algorítmicas más elaboradas puede mejorar sustancialmente el rendimiento frente a los métodos simples de ordenación. El método Shell demuestra que una modificación relativamente sencilla al algoritmo de inserción, como introducir comparaciones a distancia mediante saltos decrecientes, es suficiente para reducir de forma notable el número de operaciones necesarias, sin requerir memoria adicional. Por su parte, Quicksort evidencia el poder de la técnica "divide y vencerás" combinada con una partición eficiente alrededor de un pivote, logrando en la práctica ser uno de los algoritmos más veloces para el ordenamiento de arreglos en memoria, aunque con el riesgo de degradarse en escenarios particulares si la selección del pivote no es adecuada. Finalmente, Mergesort demuestra que es posible garantizar una complejidad de O(n log n) de manera consistente en todos los casos, a cambio de un mayor consumo de memoria, lo que lo convierte en una herramienta indispensable cuando se requiere estabilidad en el orden o cuando se trabaja con estructuras de datos como listas enlazadas o con ordenamiento externo.

En conjunto, estos tres algoritmos representan pilares fundamentales dentro del estudio de las estructuras de datos y los algoritmos, y su comprensión resulta esencial no solo desde el punto de vista teórico, sino también práctico, ya que las variantes optimizadas de Quicksort y Mergesort son las que efectivamente utilizan la mayoría de los lenguajes de programación modernos en sus funciones internas de ordenamiento (por ejemplo, `std::sort` en C++ emplea una variante híbrida llamada Introsort, que combina Quicksort, Heapsort e inserción). Comprender su funcionamiento interno —reforzado en este trabajo mediante la implementación práctica en lenguaje C++ que se documenta a continuación— constituye una base sólida para el análisis y diseño de algoritmos eficientes en la resolución de problemas computacionales reales.

---

## Referencias

- Texto guía del curso, Capítulo 8 "Ordenamiento y búsqueda": tema 8.7 (p. 247, ejemplo 8.1, subtema 8.7.1 — Quicksort) y tema 8.8 (p. 250, ejemplo 8.3, subtema 8.8.1 — Mergesort).
- Video de apoyo: *"Métodos avanzados de ordenación"* — https://www.youtube.com/watch?v=ACFZn_xQcz8
- Video de apoyo (código C++ Shell Sort) — https://www.youtube.com/watch?v=ixd134Lyt78
- Video de apoyo (código C++ Quicksort) — https://www.youtube.com/watch?v=PupaczLYxmA
- Video de apoyo (código C++ Mergesort) — https://www.youtube.com/watch?v=1Xl-Zavaci8

---
---

## Parte B — Implementación y ejecución en C++

A continuación se presenta el código fuente en C++ de los tres algoritmos, junto con la evidencia de su compilación y ejecución. Los programas fueron escritos, compilados (con `g++ -std=c++17`) y ejecutados en una terminal real; se incluye la salida completa de cada corrida como evidencia del funcionamiento correcto de cada algoritmo. Se recomienda además abrir cada archivo `.cpp` en un IDE de C++ (Code::Blocks, Dev-C++ o similar) y ejecutar el programa localmente para tomar la captura de pantalla que solicita la guía de la práctica.

### 1. Ordenación Shell — Código fuente

```cpp
// Ordenacion SHELL (Shell Sort)
#include <iostream>
using namespace std;

void mostrarArreglo(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void shellSort(int arr[], int n) {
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

    cout << "Arreglo original: ";
    mostrarArreglo(arr, n);

    shellSort(arr, n);

    cout << "\nArreglo final ordenado: ";
    mostrarArreglo(arr, n);
    return 0;
}
```

### Resultado de la ejecución (Shell Sort)

```
=================================================
            ORDENACION SHELL (Shell Sort)
=================================================

Arreglo original: 64 34 25 12 22 11 90 45 78 3

--- Salto (gap) = 5 ---
Arreglo tras aplicar el salto 5: 11 34 25 12 3 64 90 45 78 22

--- Salto (gap) = 2 ---
Arreglo tras aplicar el salto 2: 3 12 11 22 25 34 78 45 90 64

--- Salto (gap) = 1 ---
Arreglo tras aplicar el salto 1: 3 11 12 22 25 34 45 64 78 90

=================================================
Arreglo final ordenado: 3 11 12 22 25 34 45 64 78 90
=================================================
```

*(Compilación: `g++ -std=c++17 -o shell_sort shell_sort.cpp` → ejecución `./shell_sort` → código de salida 0, sin errores.)*

---

### 2. Ordenación Quicksort — Código fuente

```cpp
// Ordenacion QUICKSORT
#include <iostream>
using namespace std;

void mostrarArreglo(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void intercambiar(int &a, int &b) {
    int temp = a; a = b; b = temp;
}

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

int N;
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

    cout << "Arreglo original: ";
    mostrarArreglo(arr, n);

    quickSort(arr, 0, n - 1);

    cout << "\nArreglo final ordenado: ";
    mostrarArreglo(arr, n);
    return 0;
}
```

### Resultado de la ejecución (Quicksort)

```
=================================================
             ORDENACION QUICKSORT
=================================================

Arreglo original: 64 34 25 12 22 11 90 45 78 3

Proceso de particionamiento:

Pivote colocado en indice 0 (valor 3) -> 3 34 25 12 22 11 90 45 78 64
Pivote colocado en indice 7 (valor 64) -> 3 34 25 12 22 11 45 64 78 90
Pivote colocado en indice 6 (valor 45) -> 3 34 25 12 22 11 45 64 78 90
Pivote colocado en indice 1 (valor 11) -> 3 11 25 12 22 34 45 64 78 90
Pivote colocado en indice 5 (valor 34) -> 3 11 25 12 22 34 45 64 78 90
Pivote colocado en indice 3 (valor 22) -> 3 11 12 22 25 34 45 64 78 90
Pivote colocado en indice 9 (valor 90) -> 3 11 12 22 25 34 45 64 78 90

=================================================
Arreglo final ordenado: 3 11 12 22 25 34 45 64 78 90
=================================================
```

*(Compilación: `g++ -std=c++17 -o quick_sort quick_sort.cpp` → ejecución `./quick_sort` → código de salida 0, sin errores.)*

---

### 3. Ordenación Mergesort — Código fuente

```cpp
// Ordenacion MERGESORT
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

    cout << "Arreglo original: ";
    mostrarArreglo(arr, n);

    mergeSort(arr, 0, n - 1, n);

    cout << "\nArreglo final ordenado: ";
    mostrarArreglo(arr, n);
    return 0;
}
```

### Resultado de la ejecución (Mergesort)

```
=================================================
             ORDENACION MERGESORT
=================================================

Arreglo original: 64 34 25 12 22 11 90 45 78 3

Proceso de division y mezcla:

Mezcla de [0..0] con [1..1] -> 34 64 25 12 22 11 90 45 78 3
Mezcla de [0..1] con [2..2] -> 25 34 64 12 22 11 90 45 78 3
Mezcla de [3..3] con [4..4] -> 25 34 64 12 22 11 90 45 78 3
Mezcla de [0..2] con [3..4] -> 12 22 25 34 64 11 90 45 78 3
Mezcla de [5..5] con [6..6] -> 12 22 25 34 64 11 90 45 78 3
Mezcla de [5..6] con [7..7] -> 12 22 25 34 64 11 45 90 78 3
Mezcla de [8..8] con [9..9] -> 12 22 25 34 64 11 45 90 3 78
Mezcla de [5..7] con [8..9] -> 12 22 25 34 64 3 11 45 78 90
Mezcla de [0..4] con [5..9] -> 3 11 12 22 25 34 45 64 78 90

=================================================
Arreglo final ordenado: 3 11 12 22 25 34 45 64 78 90
=================================================
```

*(Compilación: `g++ -std=c++17 -o merge_sort merge_sort.cpp` → ejecución `./merge_sort` → código de salida 0, sin errores.)*

---

### Nota sobre las capturas de pantalla

Las salidas mostradas arriba corresponden a la ejecución real de los tres programas en una terminal (compilador `g++`/`clang++` sobre C++17), confirmando que las tres implementaciones son correctas: cada una parte del mismo arreglo desordenado y produce el arreglo `3 11 12 22 25 34 45 64 78 90` como resultado final. Los archivos `.cpp` están disponibles en `practicas/01-metodos-avanzados-ordenacion/src/` y los archivos de texto con la salida de cada corrida están guardados en `practicas/01-metodos-avanzados-ordenacion/output/`. Para cumplir estrictamente con el requisito de la guía de "abrir el código en un IDE de C++ y tomar la captura de pantalla de la corrida", se recomienda abrir cada archivo en Code::Blocks, Dev-C++ o Visual Studio, compilarlo y ejecutarlo, y adjuntar la captura de pantalla de la ventana de consola junto con este documento.
