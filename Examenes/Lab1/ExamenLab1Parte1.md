# Laboratorio 1 — Parte 1: revertir una lista doblemente enlazada

## Enunciado

Crear un programa que permita **revertir una lista doblemente enlazada en un solo
recorrido**.

## Qué se pide

- Implementar una lista doblemente enlazada genérica (`template <typename T>`), donde cada
  nodo guarda su dato y punteros al nodo anterior y al siguiente.
- Incluir las operaciones básicas para construir la lista, mostrarla y agregar elementos.
- Implementar la operación de inversión de la lista cumpliendo las restricciones del
  enunciado.
- Mostrar la lista antes y después de invertirla.

## Condiciones y casos a considerar

- La inversión debe resolverse en **un único recorrido** de la lista.
- Se deben actualizar correctamente los punteros `anterior` y `siguiente` de cada nodo.
- La cabeza y la cola de la lista deben quedar actualizadas al terminar.
- Probar al menos:
  - lista vacía,
  - lista con un solo nodo,
  - lista con varios nodos.
- Liberar toda la memoria reservada al finalizar.

## Qué se evalúa

- Uso correcto de punteros dobles.
- Cumplimiento de la restricción de un solo recorrido.
- Manejo de casos límite y ausencia de fugas de memoria.

> El código resuelto de este examen no se incluye en el repositorio; esta guía resume lo
> que se pedía.
