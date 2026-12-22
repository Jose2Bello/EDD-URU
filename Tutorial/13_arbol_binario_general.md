# 13. Árbol binario general

Un **árbol binario** es una estructura jerárquica donde cada nodo tiene como
máximo dos hijos: **izquierdo** y **derecho**. Un árbol binario **general** no
impone ninguna relación de orden entre los datos: un valor puede estar a
cualquier lado.

> No lo confundas con el **ABB** del [tutorial 08](08_arboles_binarios.md). En el
> ABB la izquierda es menor y la derecha mayor; aquí no hay regla. Eso cambia
> todo: buscar deja de ser O(log n) y pasa a ser **O(n)**.

---

## 1. Anatomía

```
                 [ 1 ]            nivel 0
                /     \
            [ 2 ]     [ 3 ]       nivel 1
            /   \     /   \
         [ 4 ] [ 5 ] [ 6 ] [ 7 ]  nivel 2
```

| Concepto | Definición |
|---|---|
| **Raíz** | El nodo sin padre (aquí el `1`). |
| **Hoja** | Nodo sin hijos (`4`, `5`, `6`, `7`). |
| **Altura** | Número de nodos del camino más largo raíz → hoja. Aquí **3**. |
| **Profundidad** | Número de aristas desde la raíz hasta un nodo. La raíz tiene 0. |
| **Grado** | Número de hijos de un nodo (0, 1 o 2). |
| **Subárbol** | Un nodo junto con todos sus descendientes. |

⚠️ Cuidado con la altura: hay libros que la cuentan en **aristas** (aquí sería 2)
y otros en **nodos** (aquí 3). En este material usamos **nodos**: árbol vacío = 0,
una hoja = 1. Sé coherente en el examen y dilo en un comentario.

---

## 2. El nodo y el patrón recursivo

```cpp
template <typename T>
class NodoBinario {
public:
    T dato;
    NodoBinario<T>* izquierda;
    NodoBinario<T>* derecha;

    NodoBinario(T valor)
        : dato(valor), izquierda(nullptr), derecha(nullptr) {}
};
```

Casi todas las operaciones de un árbol se escriben **recursivamente** con la
misma plantilla mental:

```cpp
resultado operacion(nodo) {
    if (nodo == nullptr) return casoBase;      // 1) caso base
    // 2) procesar el nodo actual
    // 3) combinar el resultado de izquierda y derecha
    return combinar(operacion(nodo->izquierda),
                    operacion(nodo->derecha));
}
```

Aprenderte ese esqueleto es más rentable que memorizar cada función.

---

## 3. Formas de un árbol binario

No es lo mismo “lleno”, “completo” y “perfecto”. Es una pregunta clásica.

| Tipo | Regla | Ejemplo válido |
|---|---|---|
| **Lleno** (*full*) | Cada nodo tiene **0 o 2** hijos (nunca exactamente 1). | `1` con hijos `2` y `3` |
| **Completo** (*complete*) | Todos los niveles llenos menos el último; ese se llena de **izquierda a derecha**. | Un montículo (heap) |
| **Perfecto** (*perfect*) | Lleno **y** todas las hojas en el mismo nivel. | Un nivel completo sin huecos |
| **Balanceado** | En **todo** nodo, las alturas de sus dos subárboles difieren como máximo en 1. | Un AVL |

```
LLENO (sí)                 COMPLETO (sí)              PERFECTO (no)
      1                        1                          1
     / \                      / \                        / \
    2   3                    2   3                      2   3
   / \                      / \  /                       \
  4   5                    4  5 6                         4
```

Fíjate: el tercer árbol es **lleno** y **completo**, pero no **perfecto**, porque
la hoja `4` está a distinto nivel que `2` y `3`.

### Cómo se comprueban

```cpp
// LLENO: cada nodo tiene 0 o 2 hijos.
bool esLleno(NodoBinario<T>* n) {
    if (n == nullptr) return true;
    if (!n->izquierda && !n->derecha) return true;
    if (!n->izquierda || !n->derecha) return false;
    return esLleno(n->izquierda) && esLleno(n->derecha);
}
```

```cpp
// COMPLETO: se usa el índice como si el árbol estuviera en un arreglo.
//   hijo izquierdo = 2*i + 1, hijo derecho = 2*i + 2
bool esCompleto(NodoBinario<T>* n, int i, int total) {
    if (n == nullptr) return true;
    if (i >= total) return false;          // hay un hueco antes del final
    return esCompleto(n->izquierda, 2*i + 1, total) &&
           esCompleto(n->derecha,   2*i + 2, total);
}
```

```cpp
// PERFECTO: lleno y todas las hojas al mismo nivel.
bool esPerfecto(NodoBinario<T>* n, int nivel, int& nivelHoja) {
    if (n == nullptr) return true;
    if (!n->izquierda && !n->derecha) {
        if (nivelHoja == -1) nivelHoja = nivel;
        return nivel == nivelHoja;
    }
    if (!n->izquierda || !n->derecha) return false;
    return esPerfecto(n->izquierda, nivel + 1, nivelHoja) &&
           esPerfecto(n->derecha,   nivel + 1, nivelHoja);
}
```

---

## 4. Cómo insertar si no hay orden

En un árbol general no existe la regla “menor a la izquierda”, así que hay que
decidir **dónde** va el nodo nuevo. Las dos formas típicas:

### 4.1 Insertar por niveles (BFS)

Se busca el primer hueco recorriendo por niveles, de izquierda a derecha. Si se
insertan `1..n` en orden, el árbol queda **completo**.

```cpp
void insertarPorNiveles(T valor) {
    NodoBinario<T>* nuevo = new NodoBinario<T>(valor);
    if (raiz == nullptr) { raiz = nuevo; return; }

    Cola<NodoBinario<T>*> pendientes;      // cola auxiliar (BFS)
    pendientes.encolar(raiz);

    while (!pendientes.estaVacia()) {
        NodoBinario<T>* actual; pendientes.desencolar(actual);
        if (!actual->izquierda) { actual->izquierda = nuevo; return; }
        pendientes.encolar(actual->izquierda);
        if (!actual->derecha) { actual->derecha = nuevo; return; }
        pendientes.encolar(actual->derecha);
    }
}
```

### 4.2 Insertar como hijo de un nodo concreto

Útil para armar formas arbitrarias (árboles torcidos, con huecos, de prueba):

```cpp
bool insertarHijo(T padre, T valor, bool aLaIzquierda) {
    NodoBinario<T>* p = buscarNodo(raiz, padre);   // búsqueda O(n)
    if (p == nullptr) return false;
    if (aLaIzquierda) {
        if (p->izquierda) return false;
        p->izquierda = new NodoBinario<T>(valor);
    } else {
        if (p->derecha) return false;
        p->derecha = new NodoBinario<T>(valor);
    }
    return true;
}
```

---

## 5. Los cuatro recorridos

| Recorrido | Orden | Árbol `[1], [2,3], [4,5,6,7]` |
|---|---|---|
| Pre-orden | raíz → izq → der | `1 2 4 5 3 6 7` |
| In-orden | izq → raíz → der | `4 2 5 1 6 3 7` |
| Post-orden | izq → der → raíz | `4 5 2 6 7 3 1` |
| Por niveles (BFS) | nivel por nivel, izq → der | `1 2 3 4 5 6 7` |

```
                 [1]
               /     \
           [2]         [3]
          /   \       /   \
       [4]   [5]   [6]   [7]
```

- **Pre-orden**: sirve para copiar/serializar un árbol.
- **In-orden**: en un **ABB** sale ordenado; en un árbol general, no significa nada especial.
- **Post-orden**: es el orden correcto para **liberar memoria** (los hijos antes que el padre).
- **Por niveles**: se hace con una **cola**; es el mismo motor que BFS.

```cpp
void inOrden(NodoBinario<T>* n) {
    if (n == nullptr) return;
    inOrden(n->izquierda);
    std::cout << n->dato << " ";
    inOrden(n->derecha);
}
```

💡 Abre [`../Plantillas/09_cola_completa.cpp`](../Plantillas/09_cola_completa.cpp)
si no recuerdas cómo se hace BFS con cola.

---

## 6. Medidas

```cpp
int altura(NodoBinario<T>* n) {
    if (n == nullptr) return 0;
    int izq = altura(n->izquierda);
    int der = altura(n->derecha);
    return 1 + (izq > der ? izq : der);       // el mayor de los dos, más 1
}

int contarNodos(NodoBinario<T>* n) {
    if (n == nullptr) return 0;
    return 1 + contarNodos(n->izquierda) + contarNodos(n->derecha);
}

int contarHojas(NodoBinario<T>* n) {
    if (n == nullptr) return 0;
    if (!n->izquierda && !n->derecha) return 1;
    return contarHojas(n->izquierda) + contarHojas(n->derecha);
}
```

Todas son **O(n)** porque, sin orden, hay que visitar todos los nodos.

---

## 7. Transformaciones

### 7.1 Espejo (invertir el árbol)

Intercambia izquierda y derecha en **todos** los nodos:

```cpp
void espejo(NodoBinario<T>* n) {
    if (n == nullptr) return;
    NodoBinario<T>* t = n->izquierda;
    n->izquierda = n->derecha;
    n->derecha = t;
    espejo(n->izquierda);
    espejo(n->derecha);
}
```

Aplicarlo dos veces devuelve el árbol original.

### 7.2 Copia profunda

Nunca copies el puntero `raiz` (“copia superficial”): las dos variables
apuntarían a los mismos nodos y el destructor borraría dos veces. Copia nodo por
nodo:

```cpp
NodoBinario<T>* copiar(NodoBinario<T>* n) {
    if (n == nullptr) return nullptr;
    NodoBinario<T>* nuevo = new NodoBinario<T>(n->dato);
    nuevo->izquierda = copiar(n->izquierda);
    nuevo->derecha   = copiar(n->derecha);
    return nuevo;
}
```

### 7.3 Igualdad estructural

Dos árboles son iguales si tienen la misma forma **y** los mismos datos:

```cpp
bool sonIguales(NodoBinario<T>* a, NodoBinario<T>* b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return a->dato == b->dato &&
           sonIguales(a->izquierda, b->izquierda) &&
           sonIguales(a->derecha,   b->derecha);
}
```

---

## 8. Consultas

### 8.1 Buscar (O(n))

Sin orden no se puede descartar ninguna rama:

```cpp
bool buscar(NodoBinario<T>* n, T valor) {
    if (n == nullptr) return false;
    if (n->dato == valor) return true;
    return buscar(n->izquierda, valor) || buscar(n->derecha, valor);
}
```

### 8.2 Camino desde la raíz hasta un nodo

Se guarda el camino en un arreglo y se retrocede si no se encuentra:

```cpp
bool camino(NodoBinario<T>* n, T valor, NodoBinario<T>** c, int& largo) {
    if (n == nullptr) return false;
    c[largo++] = n;
    if (n->dato == valor) return true;
    if (camino(n->izquierda, valor, c, largo)) return true;
    if (camino(n->derecha,   valor, c, largo)) return true;
    largo--;                           // este nodo no lleva al valor
    return false;
}
```

### 8.3 Ancestro común más bajo (LCA)

El primer nodo desde el que `a` y `b` quedan en ramas distintas:

```cpp
NodoBinario<T>* lca(NodoBinario<T>* n, T a, T b) {
    if (n == nullptr) return nullptr;
    if (n->dato == a || n->dato == b) return n;
    NodoBinario<T>* izq = lca(n->izquierda, a, b);
    NodoBinario<T>* der = lca(n->derecha, a, b);
    if (izq && der) return n;          // se separan aquí: este es el LCA
    return izq ? izq : der;
}
```

### 8.4 Diámetro

El camino más largo entre dos nodos del árbol. Se calcula en **una pasada**:
para cada nodo, el camino que pasa por él mide `alturaIzq + alturaDer`.

```cpp
int diametro(NodoBinario<T>* n, int& alturaSalida) {
    if (n == nullptr) { alturaSalida = 0; return 0; }
    int hi = 0, hd = 0;
    int di = diametro(n->izquierda, hi);
    int dd = diametro(n->derecha, hd);
    alturaSalida = 1 + (hi > hd ? hi : hd);
    int pasaPorNodo = hi + hd;         // se mide en ARISTAS
    return (pasaPorNodo > di)
         ? (pasaPorNodo > dd ? pasaPorNodo : dd)
         : (di > dd ? di : dd);
}
```

---

## 9. Complejidades

| Operación | Coste | Por qué |
|---|---|---|
| Recorridos | O(n) | Se visitan todos los nodos |
| Altura / contar nodos / hojas | O(n) | Recorren todo |
| Buscar / mínimo / máximo | O(n) | No hay orden que permita descartar |
| Insertar como hijo | O(n) | Hay que localizar el padre |
| Insertar por niveles | O(n) | Recorre por niveles hasta el hueco |
| Espejo / copia | O(n) | Toca todos los nodos |
| Destruir | O(n) | Libera todos los nodos |
| Memoria | O(n) | Un nodo por elemento |

Comparación rápida:

| | Árbol binario general | ABB | AVL |
|---|---|---|---|
| Orden interno | No | Sí | Sí |
| Buscar | O(n) | O(log n) promedio | O(log n) garantizado |
| Insertar | O(n) | O(log n) | O(log n) |
| Uso típico | jerarquías, expresiones | diccionario ordenado | índice siempre rápido |

---

## 10. Errores típicos

1. **Confundir árbol binario con ABB.** En el general no puedes bajar solo por
   la izquierda o la derecha al buscar.
2. **Destruir en pre-orden.** Si borras el padre primero pierdes la dirección de
   los hijos. Siempre **post-orden**: hijos y luego el padre.
3. **Copiar superficialmente.** `ArbolBinario copia = original;` con el
   constructor por defecto apunta a los mismos nodos → doble `delete`.
4. **Medir la altura en nodos en un sitio y en aristas en otro.** Elige una
   convención y coméntala.
5. **Creer que “lleno” y “completo” son lo mismo.** No lo son (ver sección 3).
6. **Olvidar el caso base `nullptr`.** Toda función recursiva de árbol empieza
   por ahí.
7. **LCA por valor asumiendo duplicados.** La versión simple supone que no hay
   valores repetidos.

---

## 11. Autoevaluación (respuestas al final)

1. ¿Cuánto tarda buscar en un árbol binario general y por qué?
2. ¿Qué diferencia hay entre árbol lleno, completo y perfecto?
3. ¿En qué orden se destruye un árbol y por qué?
4. ¿Cómo se calcula el diámetro en una sola pasada?
5. ¿Qué devuelve `esCompleto` para un árbol vacío?
6. ¿Por qué la copia por defecto de un árbol es peligrosa?

<details>
<summary>Respuestas</summary>

1. **O(n)**, porque no hay orden que permita descartar una rama: hay que revisar
   todos los nodos.
2. **Lleno**: cada nodo tiene 0 o 2 hijos. **Completo**: todos los niveles llenos
   salvo el último, que se llena de izquierda a derecha. **Perfecto**: lleno y
   todas las hojas al mismo nivel.
3. En **post-orden** (izquierda, derecha, raíz): primero los hijos y al final el
   padre. Si se borra el padre primero, se pierden los punteros a los hijos.
4. Con una recursión que devuelve la altura del subárbol y, a la vez, calcula
   `alturaIzquierda + alturaDerecha` en cada nodo, quedándose con el máximo.
5. `true` (por convención: el árbol vacío cumple las propiedades).
6. Porque copia solo el puntero `raiz`: los dos árboles comparten los mismos
   nodos y, al destruirse, se produce un **doble `delete`**.

</details>

---

📄 Plantilla completa y verificada:
[`../Plantillas/12_arbol_binario.cpp`](../Plantillas/12_arbol_binario.cpp)

Ver también: [08. Árboles binarios y ABB](08_arboles_binarios.md) ·
[12. Árboles AVL](12_arboles_avl.md) ·
[Volver al README](../README.md)
