# 12. Árboles AVL y rotaciones

Un **AVL** (Adelson-Velsky y Landis, 1962) es un **árbol binario de búsqueda que se
mantiene balanceado solo**. Es la respuesta al problema del tutorial 08: un ABB normal
puede degenerar en una lista cuando los datos llegan ordenados.

```
ABB con 1, 2, 3, 4, 5          AVL con 1, 2, 3, 4, 5
        [1]                            [2]
          \                           /   \
          [2]                      [1]     [4]
            \                             /   \
            [3]                        [3]     [5]
              \
              [4]
                \
                [5]                 altura = 3, buscar O(log n)
altura = 5, buscar O(n)
```

| Operación | ABB normal (peor caso) | AVL |
|---|---|---|
| Buscar | O(n) | **O(log n)** |
| Insertar | O(n) | **O(log n)** |
| Borrar | O(n) | **O(log n)** |
| Recorrer | O(n) | O(n) |

El precio del AVL es un poco de memoria extra (la altura en cada nodo) y el costo de
las rotaciones, que es **O(1)** por nodo reparado.

---

## 1. El factor de equilibrio (FE)

Cada nodo guarda su altura (una hoja mide 1, un nodo nulo mide 0). Con eso se calcula:

```
FE(nodo) = altura(subárbol izquierdo) - altura(subárbol derecho)
```

Un árbol es AVL si **en todos los nodos** se cumple:

```
-1 <= FE <= +1
```

| FE | Significado |
|---|---|
| `+1` | la izquierda es 1 nivel más alta |
| `0` | los dos lados miden igual |
| `-1` | la derecha es 1 nivel más alta |
| `+2` o más | desequilibrio por la **izquierda** → hay que rotar |
| `-2` o menos | desequilibrio por la **derecha** → hay que rotar |

```cpp
template <typename T>
class NodoAVL {
public:
    T dato;
    NodoAVL<T>* izquierda;
    NodoAVL<T>* derecha;
    int altura;                       // 1 = hoja, 0 = nulo

    NodoAVL(T valor)
        : dato(valor), izquierda(nullptr), derecha(nullptr), altura(1) {}
};

int alturaDe(NodoAVL<T>* n) { return n == nullptr ? 0 : n->altura; }

void actualizarAltura(NodoAVL<T>* n) {
    if (n == nullptr) return;
    int izq = alturaDe(n->izquierda);
    int der = alturaDe(n->derecha);
    n->altura = 1 + (izq > der ? izq : der);
}

int factorDe(NodoAVL<T>* n) {
    if (n == nullptr) return 0;
    return alturaDe(n->izquierda) - alturaDe(n->derecha);
}
```

> 💡 La altura se **actualiza al volver de la recursión**, de abajo hacia arriba. Por eso
> es tan importante el patrón *"recibo un nodo, devuelvo un nodo"*: después de insertar o
> borrar, el mismo camino de vuelta sirve para recalcular alturas y rotar.

---

## 2. Las rotaciones: la idea

Una rotación **no crea ni borra nodos**: solo cambia 3 punteros para que el subárbol
quede menos alto y siga siendo un ABB. Como mueve punteros, cuesta **O(1)**.

Hay dos rotaciones simples y dos dobles:

| Caso | FE del nodo | FE del hijo | Rotación | Nombre |
|---|---|---|---|---|
| **LL** | `+2` | izquierdo `>= 0` | simple a la **derecha** | `rotacionDerecha` |
| **RR** | `-2` | derecho `<= 0` | simple a la **izquierda** | `rotacionIzquierda` |
| **LR** | `+2` | izquierdo `< 0` | doble **izquierda-derecha** | `rotacionIzquierdaDerecha` |
| **RL** | `-2` | derecho `> 0` | doble **derecha-izquierda** | `rotacionDerechaIzquierda` |

La regla para no equivocarse: **el lado que está cargado dice hacia dónde NO hay que
rotar primero**. Si está cargado a la izquierda (`+2`), la rotación principal es a la
derecha; si el hijo izquierdo ya está cargado a la derecha, primero se endereza con una
rotación izquierda (de ahí la doble).

---

## 3. Rotación simple a la derecha (caso LL)

Ocurre cuando se inserta en el **izquierda-izquierda**: el nodo queda con FE `+2` y su
hijo izquierdo con FE `>= 0`.

```
        y                      x
       / \                    / \
      x   C      ->          A   y
     / \                        / \
    A   B                      B   C
```

```cpp
NodoAVL<T>* rotacionDerecha(NodoAVL<T>* y) {
    NodoAVL<T>* x = y->izquierda;      // x será la nueva raíz
    NodoAVL<T>* B = x->derecha;        // B cambia de padre

    x->derecha   = y;
    y->izquierda = B;

    actualizarAltura(y);               // primero el que quedó abajo
    actualizarAltura(x);               // después el que subió
    return x;
}
```

Ejemplo real insertando `30, 20, 10`:

```
  [30]                [20]
  /        ->        /    \
[20]              [10]   [30]
/
[10]
```

---

## 4. Rotación simple a la izquierda (caso RR)

Es la **simétrica** de la anterior. El nodo tiene FE `-2` y su hijo derecho FE `<= 0`.

```
      x                          y
     / \                        / \
    A   y          ->          x   C
       / \                    / \
      B   C                  A   B
```

```cpp
NodoAVL<T>* rotacionIzquierda(NodoAVL<T>* x) {
    NodoAVL<T>* y = x->derecha;        // y será la nueva raíz
    NodoAVL<T>* B = y->izquierda;      // B cambia de padre

    y->izquierda = x;
    x->derecha   = B;

    actualizarAltura(x);
    actualizarAltura(y);
    return y;
}
```

Ejemplo insertando `10, 20, 30`:

```
[10]                    [20]
  \        ->          /    \
  [20]              [10]   [30]
    \
    [30]
```

---

## 5. Rotación doble izquierda-derecha (caso LR)

La simple no basta cuando el nodo tiene FE `+2` pero su **hijo izquierdo está cargado a
la derecha** (FE `< 0`). Hay que hacer **dos rotaciones**:

1. rotación **izquierda** sobre el hijo izquierdo `x`;
2. rotación **derecha** sobre la raíz `z`.

```
     z              z                 y
    / \            / \               / \
   x   D   ->     y   D     ->      x   z
  / \            / \               / \ / \
 A   y          x   C             A  B C  D
    / \        / \
   B   C      A   B
```

```cpp
NodoAVL<T>* rotacionIzquierdaDerecha(NodoAVL<T>* z) {
    z->izquierda = rotacionIzquierda(z->izquierda);   // paso 1
    return rotacionDerecha(z);                        // paso 2
}
```

Ejemplo insertando `30, 10, 20`:

```
  [30]            [30]              [20]
  /        ->     /        ->       /  \
[10]           [20]             [10]  [30]
   \           /
   [20]      [10]
```

---

## 6. Rotación doble derecha-izquierda (caso RL)

Simétrica de la anterior: FE `-2` y el hijo derecho con FE `> 0`.

1. rotación **derecha** sobre el hijo derecho `z`;
2. rotación **izquierda** sobre la raíz `x`.

```
    x              x                 y
   / \            / \               / \
  A   z    ->    A   y      ->     x   z
     / \            / \           / \ / \
    y   D          B   z         A  B C  D
   / \                / \
  B   C              C   D
```

```cpp
NodoAVL<T>* rotacionDerechaIzquierda(NodoAVL<T>* x) {
    x->derecha = rotacionDerecha(x->derecha);         // paso 1
    return rotacionIzquierda(x);                      // paso 2
}
```

Ejemplo insertando `10, 30, 20`:

```
[10]              [10]                [20]
  \        ->        \        ->      /  \
  [30]              [20]          [10]  [30]
  /                   \
[20]                 [30]
```

---

## 7. Insertar en un AVL

Es la inserción del ABB, pero **al volver de la recursión** se actualiza la altura y se
rebalancea:

```cpp
NodoAVL<T>* insertarEn(NodoAVL<T>* nodo, T valor) {
    if (nodo == nullptr) return new NodoAVL<T>(valor);

    if (valor < nodo->dato)
        nodo->izquierda = insertarEn(nodo->izquierda, valor);
    else if (valor > nodo->dato)
        nodo->derecha = insertarEn(nodo->derecha, valor);
    else
        return nodo;                       // sin duplicados

    return rebalancear(nodo);              // al subir
}

NodoAVL<T>* rebalancear(NodoAVL<T>* nodo) {
    actualizarAltura(nodo);
    int fe = factorDe(nodo);

    if (fe > 1) {                                       // izquierda cargada
        if (factorDe(nodo->izquierda) < 0)
            return rotacionIzquierdaDerecha(nodo);      // LR
        return rotacionDerecha(nodo);                   // LL
    }

    if (fe < -1) {                                      // derecha cargada
        if (factorDe(nodo->derecha) > 0)
            return rotacionDerechaIzquierda(nodo);      // RL
        return rotacionIzquierda(nodo);                 // RR
    }

    return nodo;                                        // ya está bien
}
```

### Traza: insertar 1, 2, 3, 4, 5, 6, 7

| Insertar | Estado (raíz) | ¿Rota? |
|---|---|---|
| 1 | `1` | no |
| 2 | `1 \ 2` | no (FE de 1 = -1) |
| 3 | `1 \ 2 \ 3` | **sí**: RR en 1 → raíz `2` |
| 4 | `2 / 1, \ 3 \ 4` | no (FE de 2 = -1) |
| 5 | `... 3 \ 4 \ 5` | **sí**: RR en 3 → raíz `4` (2 sigue bien) |
| 6 | ... | FE de 4 = -1, no rota |
| 7 | ... | **sí**: RR en 6 → y puede subir otra rotación |

Resultado final: altura 3 con 7 nodos (un ABB ordenado habría tenido altura 7).

---

## 8. Borrar en un AVL

Se borra como en el ABB (los 3 casos) y se rebalancea al volver. Ojo: **borrar puede
provocar varias rotaciones** a lo largo del camino, no solo una.

```cpp
NodoAVL<T>* borrarEn(NodoAVL<T>* nodo, T valor) {
    if (nodo == nullptr) return nullptr;

    if (valor < nodo->dato) {
        nodo->izquierda = borrarEn(nodo->izquierda, valor);
    } else if (valor > nodo->dato) {
        nodo->derecha = borrarEn(nodo->derecha, valor);
    } else {
        // caso 1 y 2: hoja o un solo hijo
        if (nodo->izquierda == nullptr || nodo->derecha == nullptr) {
            NodoAVL<T>* hijo = nodo->izquierda != nullptr
                             ? nodo->izquierda
                             : nodo->derecha;
            delete nodo;
            return hijo;
        }

        // caso 3: dos hijos -> sucesor in-orden
        NodoAVL<T>* sucesor = minimoDe(nodo->derecha);
        nodo->dato = sucesor->dato;
        nodo->derecha = borrarEn(nodo->derecha, sucesor->dato);
    }

    return rebalancear(nodo);      // repara al subir
}
```

### ¿Por qué una inserción rota como máximo una vez y un borrado varias?

- **Insertar** aumenta la altura de **una sola** rama. La primera rotación que se hace
  devuelve la altura original del subárbol, así que los ancestros ya no se desbalancean.
- **Borrar** puede **disminuir** la altura de un subárbol. Al subir, el padre puede
  quedar desbalanceado y rotar, y esa rotación puede reducir otra vez la altura: hay que
  seguir revisando hasta la raíz. Por eso el `rebalancear` va en **cada** nivel.

---

## 9. Comprobar que un AVL es correcto

Tres condiciones que siempre deben cumplirse:

```cpp
bool esABB(NodoAVL<T>* n, const T* menor, const T* mayor) {
    if (n == nullptr) return true;
    if (menor != nullptr && n->dato <= *menor) return false;
    if (mayor != nullptr && n->dato >= *mayor) return false;
    return esABB(n->izquierda, menor, &n->dato) &&
           esABB(n->derecha, &n->dato, mayor);
}

bool esAVL(NodoAVL<T>* n) {
    if (n == nullptr) return true;
    int fe = factorDe(n);
    if (fe < -1 || fe > 1) return false;
    return esAVL(n->izquierda) && esAVL(n->derecha);
}
```

Además, `altura` de cada nodo debe ser exactamente `1 + max(altura hijos)`. La plantilla
trae `validar()` que comprueba las tres cosas a la vez.

> ⚠️ Ojo con `esABB` usando solo el dato del padre: es un error clásico. "Todo lo de la
> izquierda es menor que el padre" **no basta**; hay que arrastrar los límites `menor` y
> `mayor` de todo el camino, porque un nieto puede violar el orden con un ancestro.

---

## 10. Errores típicos con AVL

| # | Error | Cómo se corrige |
|---|---|---|
| 1 | Elegir mal la rotación | mirar también el FE del hijo: `+2` con hijo `< 0` = **LR**, no LL |
| 2 | No actualizar alturas | `actualizarAltura` **de abajo hacia arriba**, en cada vuelta |
| 3 | Actualizar alturas en el orden contrario | primero el nodo que baja (`y`), luego el que sube (`x`) |
| 4 | Hacer la doble como dos simples sobre la raíz | la primera rotación va sobre el **hijo**, no sobre la raíz |
| 5 | Olvidar que borrar puede rotar varias veces | `rebalancear` en **todos** los niveles |
| 6 | Comparar solo con el padre al validar | usar límites `menor`/`mayor` |
| 7 | Meter duplicados | decidir: ignorarlos (ABB clásico) o guardar un contador |

---

## 11. Resumen

```
AVL = ABB + altura en cada nodo + |FE| <= 1

FE = altura(izq) - altura(der)

+2  →  LL (hijo izq >= 0): rotación simple DERECHA
+2  →  LR (hijo izq <  0): rotación doble  IZQUIERDA-DERECHA
-2  →  RR (hijo der <= 0): rotación simple IZQUIERDA
-2  →  RL (hijo der >  0): rotación doble  DERECHA-IZQUIERDA

Insertar: baja por el ABB y repara al subir (1 rotación como máximo).
Borrar  : baja por el ABB y repara al subir (puede rotar varias veces).
```

📄 Plantilla completa: [`11_arbol_avl.cpp`](../Plantillas/11_arbol_avl.cpp)

---

Ver también: [08. Árboles binarios y ABB](08_arboles_binarios.md) ·
[13. Árbol binario general](13_arbol_binario_general.md) ·
[Volver al índice](../README.md)
