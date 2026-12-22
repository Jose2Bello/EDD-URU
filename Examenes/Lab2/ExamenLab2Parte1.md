# Laboratorio 2 — Parte 1: ordenar una pila usando solo pilas

## Enunciado

Crear un programa que ordene una pila de nodos desordenados de **mayor (fondo) a menor
(cima)** usando solo pilas, y que en ningún momento del algoritmo exista un nodo de mayor
valor encima de un nodo de menor valor.

## Qué se pide

- Implementar una pila genérica con nodos enlazados.
- Cargar una pila con valores desordenados.
- Ordenar la pila respetando el orden indicado:
  - el valor más grande queda en el fondo,
  - el valor más pequeño queda en la cima.
- Mostrar la pila antes y después de ordenarla.

## Condiciones y casos a considerar

- Solo se pueden usar operaciones propias de pilas (apilar, desapilar, consultar la cima y
  comprobar si está vacía).
- La restricción de orden debe cumplirse **durante todo el algoritmo**, no solo al final:
  nunca puede quedar un nodo de mayor valor por encima de uno de menor valor.
- Considerar valores repetidos.
- Considerar la pila vacía o con un solo elemento.
- Liberar toda la memoria reservada.

## Qué se evalúa

- Respeto de la restricción de usar únicamente pilas.
- Mantenimiento del invariante de orden durante el proceso.
- Manejo de casos límite y memoria.

> El código resuelto de este examen no se incluye en el repositorio; esta guía resume lo
> que se pedía.
