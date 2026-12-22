# Exámenes de laboratorio de EDD

Resoluciones de exámenes y laboratorios, agrupadas por evaluación.

## Laboratorio 1

| Archivo | Enunciado | Ejecución |
|---|---|---|
| [`Lab1/ExamenLab1Parte1.cpp`](Lab1/ExamenLab1Parte1.cpp) | Revertir una lista doblemente enlazada en un solo recorrido | Demostración automática |
| [`Lab1/ExamenLab1Parte2.cpp`](Lab1/ExamenLab1Parte2.cpp) | Eliminar nodos por saltos en una lista circular doble | Pide cantidad de nodos y saltos por teclado |

## Laboratorio 2

| Archivo | Enunciado | Ejecución |
|---|---|---|
| [`Lab2/ExamenLab2Parte1.cpp`](Lab2/ExamenLab2Parte1.cpp) | Ordenar una pila de mayor a menor usando solo pilas | Demostración automática |
| [`Lab2/ExamenLab2Parte2.cpp`](Lab2/ExamenLab2Parte2.cpp) | Evaluar sumas y restas con una pila (máximo 5 operaciones) | Pide una expresión por teclado |

## Examen de árboles

| Archivo | Enunciado | Ejecución |
|---|---|---|
| [`Arboles/ExamenParte1.cpp`](Arboles/ExamenParte1.cpp) | Árbol por niveles donde cada nivel supera al siguiente, con inserción y eliminación | Menú interactivo |
| [`Arboles/ExamenParte2.cpp`](Arboles/ExamenParte2.cpp) | Rama raíz-hoja de menor suma y árbol binario balanceado con esos nodos | Demostración automática |
| [`Arboles/examenArbolesBello.rar`](Arboles/examenArbolesBello.rar) | Entrega original empaquetada del examen de árboles | Archivo comprimido |

## Compilar

```powershell
.\compilar_examenes.bat           # compila todos los .cpp en Examenes\
```

O un archivo individual:

```powershell
g++ -std=c++17 -Wall -Wextra -O2 -static Examenes\Lab1\ExamenLab1Parte1.cpp -o Examenes\Lab1\ExamenLab1Parte1.exe
.\Examenes\Lab1\ExamenLab1Parte1.exe
```

El script solo compila; los exámenes interactivos se ejecutan manualmente.

## Equivalencias con los nombres originales

Los archivos estaban sueltos en la raíz del repositorio. Se renombraron para mantener
un orden consistente:

| Nombre original | Ubicación actual |
|---|---|
| `ExameLabBello.cpp` | `Examenes/Lab1/ExamenLab1Parte1.cpp` |
| `ExamenLabBello2.cpp` | `Examenes/Lab1/ExamenLab1Parte2.cpp` |
| `ExamenLab2JoseBello.cpp` | `Examenes/Lab2/ExamenLab2Parte1.cpp` |
| `ExamenLab2parte2bello.cpp` | `Examenes/Lab2/ExamenLab2Parte2.cpp` |
| `examenArboles/ExamenParte1.cpp` | `Examenes/Arboles/ExamenParte1.cpp` |
| `examenArboles/ExamenParte2.cpp` | `Examenes/Arboles/ExamenParte2.cpp` |
| `examenArboles/examenArbolesBello.rar` | `Examenes/Arboles/examenArbolesBello.rar` |

Volver al [README principal](../README.md).
