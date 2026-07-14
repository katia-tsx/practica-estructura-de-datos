# Práctica de Estructura de Datos

Repositorio de prácticas del curso **Estructura de Datos y Algoritmos** (Ingeniería de Software — UNICDA). Cada práctica vive en su propia carpeta dentro de `practicas/`, con su código fuente en C++, sus binarios compilados y la evidencia real de ejecución.

## Estructura del proyecto

```
practica-estructura-de-datos/
├── docs/                                   # Ensayos y documentos de entrega
│   ├── Ensayo_Metodos_Avanzados_Ordenacion.md
│   └── Ensayo_Metodos_Avanzados_Ordenacion_APA.docx
│
└── practicas/
    └── 01-metodos-avanzados-ordenacion/     # Shell Sort, Quicksort, Mergesort
        ├── src/                             # Código fuente (.cpp)
        ├── bin/                             # Binarios compilados (ignorado por git)
        └── output/                          # Salida real de cada ejecución (.txt)
```

Cada práctica nueva se agrega como `practicas/NN-nombre-de-la-practica/`, siguiendo el mismo patrón `src/` → `bin/` → `output/`. Así el repositorio escala sin mezclar el código de una práctica con el de otra.

## Práctica 01 — Métodos avanzados de ordenación

Implementación y ejecución de tres algoritmos de ordenación avanzada:

| Algoritmo | Archivo fuente | Complejidad (peor caso) | Estable |
|---|---|---|---|
| Shell Sort | `src/shell_sort.cpp` | O(n²) | No |
| Quicksort | `src/quick_sort.cpp` | O(n²) | No |
| Mergesort | `src/merge_sort.cpp` | O(n log n) | Sí |

El ensayo completo (introducción, desarrollo y conclusión, con referencias APA) está en [`docs/Ensayo_Metodos_Avanzados_Ordenacion_APA.docx`](docs/Ensayo_Metodos_Avanzados_Ordenacion_APA.docx).

### Cómo compilar y ejecutar

```bash
cd practicas/01-metodos-avanzados-ordenacion
mkdir -p bin

g++ -std=c++17 -O2 -o bin/shell_sort src/shell_sort.cpp && ./bin/shell_sort
g++ -std=c++17 -O2 -o bin/quick_sort src/quick_sort.cpp && ./bin/quick_sort
g++ -std=c++17 -O2 -o bin/merge_sort src/merge_sort.cpp && ./bin/merge_sort
```

La salida de cada corrida ya ejecutada queda documentada en `output/salida_*.txt`.

## Requisitos

- Compilador C++ con soporte para C++17 (`g++` o `clang++`).

## Licencia

Uso académico — Katia Nathaly Pujols Almanzar, matrícula 2025-0089.
