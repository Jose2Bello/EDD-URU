# Examen de árboles — Parte 2: rama de menor suma y árbol balanceado

## Enunciado

Con el árbol del ejercicio anterior, calcular la rama desde la raíz con el menor valor en
la suma de sus nodos, y a partir de dichos nodos crear un árbol binario normal balanceado.

## Qué se pide

- Reutilizar el árbol ordenado por niveles de la Parte 1.
- Recorrer todas las ramas completas desde la raíz hasta una hoja.
- Calcular la suma de los valores de cada rama y encontrar la de **menor suma**.
- Mostrar:
  - los nodos de la rama seleccionada, desde la raíz hasta la hoja,
  - la suma total de esa rama.
- Construir un árbol binario balanceado con los nodos de esa rama.
- Mostrar el árbol resultante (por ejemplo, mediante su recorrido in-orden y su estructura).

## Condiciones y casos a considerar

- Una rama termina cuando el nodo no tiene hijos (hoja).
- Si el árbol está vacío, informarlo sin intentar calcular la rama.
- Considerar cómo se construye un árbol balanceado a partir de una secuencia ordenada de
  valores y cómo se elige la raíz para que las alturas queden equilibradas.
- Liberar toda la memoria reservada por el árbol resultante.

## Qué se evalúa

- Correcta búsqueda de la rama raíz-hoja de menor suma.
- Construcción de un árbol binario balanceado con esos nodos.
- Impresión clara de la rama, la suma y el árbol resultante.

> El código resuelto de este examen no se incluye en el repositorio; esta guía resume lo
> que se pedía.
