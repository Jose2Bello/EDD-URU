# Examen de árboles — Parte 1: árbol binario ordenado por niveles

## Enunciado

Crear un árbol binario donde los valores se acomoden de tal manera que todos los nodos de
un nivel superior (la raíz es el nodo más grande) sean mayores que todos aquellos en un
nivel inferior. Ajustar el árbol cuando se elimine o se agregue un valor para no perder el
orden.

Se representa con un arreglo en orden por niveles (como un heap):

```text
nivel 0: índice 0
nivel 1: índices 1..2
nivel 2: índices 3..6
nivel 3: índices 7..14
...
```

Para que se cumpla la propiedad, el arreglo se mantiene ordenado de mayor a menor: al
insertar se busca su posición y al eliminar se corre el resto.

## Qué se pide

- Representar el árbol mediante un arreglo en orden por niveles, con capacidad máxima
  definida (por ejemplo, 100 elementos).
- Implementar las operaciones:
  - insertar un valor manteniendo la propiedad de orden,
  - eliminar un valor manteniendo la propiedad de orden,
  - comprobar si el árbol está vacío y su tamaño,
  - mostrar el contenido del árbol.
- Ofrecer un menú interactivo para probar las operaciones hasta que el usuario decida
  salir.

## Condiciones y casos a considerar

- La raíz debe ser siempre el valor mayor.
- Todos los valores de un nivel deben ser mayores que todos los del nivel siguiente.
- Al eliminar, el arreglo debe compactarse para no dejar huecos.
- Informar si el árbol está lleno al insertar, o si el valor a eliminar no existe.
- Considerar árbol vacío, un solo elemento y valores repetidos.

## Qué se evalúa

- Cumplimiento de la propiedad de orden entre niveles.
- Correcto ajuste del arreglo al insertar y eliminar.
- Manejo de casos límite y del menú interactivo.

> El código resuelto de este examen no se incluye en el repositorio; esta guía resume lo
> que se pedía.
