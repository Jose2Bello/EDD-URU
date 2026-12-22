# Laboratorio 1 — Parte 2: eliminación por saltos en lista circular doble

## Enunciado

Crear un programa que vaya eliminando los nodos de una **lista doblemente enlazada
circular** en base a sus posiciones. Por ejemplo, borrar de dos en dos: se borra el primer
nodo, se saltan dos posiciones y se borra el nodo correspondiente.

Se debe ingresar la cantidad de nodos que se quieren saltar antes de empezar la secuencia
de eliminación. Mostrar el dato del nodo que se vaya a borrar cada vez.

## Qué se pide

- Implementar una lista doblemente enlazada circular: el último nodo enlaza con el primero
  y el primero con el último.
- Pedir al usuario:
  1. la cantidad de nodos que tendrá la lista,
  2. la cantidad de nodos a saltar entre cada eliminación.
- Recorrer circularmente la lista eliminando nodos según la secuencia indicada.
- Mostrar el dato de cada nodo antes de eliminarlo.
- Mostrar cómo queda la lista al finalizar.

## Condiciones y casos a considerar

- Al eliminar un nodo deben actualizarse los enlaces `anterior` y `siguiente` de sus
  vecinos.
- Si la lista queda con un solo nodo, ese nodo debe seguir apuntando a sí mismo.
- Si se elimina el último nodo, la lista queda vacía y no debe quedar ningún puntero
  colgando.
- Considerar qué pasa si la cantidad de nodos a saltar es 0, mayor o igual al tamaño
  actual de la lista.
- Liberar toda la memoria reservada.

## Ejemplo de comportamiento

Con una lista `1 -> 2 -> 3 -> 4 -> 5` y 2 nodos a saltar, la secuencia empieza borrando el
primer nodo, salta dos posiciones, borra el siguiente, y así sucesivamente, mostrando en
cada paso el dato eliminado.

> El código resuelto de este examen no se incluye en el repositorio; esta guía resume lo
> que se pedía.
