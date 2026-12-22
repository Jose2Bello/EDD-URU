# Prácticas de EDD

Código de las prácticas del curso, separado de las plantillas genéricas y de los
ejercicios resueltos.

| Archivo | Tema | Ejecución |
|---|---|---|
| [`PracticaEDD.cpp`](PracticaEDD.cpp) | Lista simplemente enlazada original | **No compila a propósito**: conserva los errores analizados en el [Tutorial 03](../Tutorial/03_lista_simplemente_enlazada.md) |
| [`PracticaEDD2.cpp`](PracticaEDD2.cpp) | Lista circular doble: reproductor de música | Interactiva por consola |
| [`PracticaLabPilas.cpp`](PracticaLabPilas.cpp) | Pila con arreglo y paso de elementos a una cola | Lee 5 valores por teclado |
| [`PracticaArboles.cpp`](PracticaArboles.cpp) | Árbol AVL: cálculo e impresión del factor de equilibrio | Demostración automática |

## Compilar

```powershell
.\compilar_practicas.bat          # compila todas menos PracticaEDD.cpp (errores intencionales)
```

O un archivo individual:

```powershell
g++ -std=c++17 -Wall -Wextra -O2 -static Practicas\PracticaArboles.cpp -o Practicas\PracticaArboles.exe
.\Practicas\PracticaArboles.exe
```

El script solo compila; las prácticas interactivas se ejecutan manualmente para no
quedarse esperando entrada por teclado.

Volver al [README principal](../README.md).
