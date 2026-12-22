# Laboratorio 2 — Parte 2: evaluar sumas y restas con una pila

## Enunciado

Crear un programa que procese los caracteres de una expresión similar a `"4+5"` y dé el
resultado de las operaciones. Las expresiones tienen como máximo 5 operaciones entre suma
y resta.

Ejemplos:

- `"6+8-4"`
- `"2+5+5+5+65-1"`

## Qué se pide

- Implementar una pila de caracteres con nodos enlazados.
- Leer una expresión formada por números, signos `+` y signos `-`.
- Evaluar la expresión respetando la precedencia natural de suma y resta (se resuelven de
  izquierda a derecha).
- Mostrar el resultado por pantalla.

## Condiciones y casos a considerar

- Los números pueden tener **más de un dígito** (`65` en el ejemplo).
- Validar que la expresión:
  - no tenga más de 5 operaciones,
  - tenga una estructura válida (no empezar ni terminar con un operador, no tener dos
    operadores seguidos, no contener caracteres inválidos).
- Informar cuando la expresión no sea válida en lugar de producir un resultado incorrecto.
- Liberar toda la memoria reservada.

## Qué se evalúa

- Uso correcto de la pila para procesar la expresión.
- Manejo de números de varios dígitos.
- Validación de la entrada y casos de error.

> El código resuelto de este examen no se incluye en el repositorio; esta guía resume lo
> que se pedía.
