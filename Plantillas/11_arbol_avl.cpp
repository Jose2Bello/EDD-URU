/* ============================================================================
   PLANTILLA 11 - Arbol AVL (ABB balanceado)
   Archivo : 11_arbol_avl.cpp

   Librerias: SOLO <iostream>.

   QUE ES UN AVL
   Es un arbol binario de busqueda que, ademas de cumplir la propiedad del ABB,
   mantiene en TODO nodo un factor de equilibrio (FE) entre -1 y +1:

        FE = altura(subarbol izquierdo) - altura(subarbol derecho)
        |FE| <= 1

   Si al insertar o borrar el FE se sale de ese rango, el arbol se repara con
   una rotacion. Asi la altura siempre es O(log n) y buscar/insertar/borrar
   cuesta O(log n) en el peor caso (un ABB normal puede degenerar en O(n)).

   LAS 4 ROTACIONES
   ----------------------------------------------------------------------
   Caso LL (izquierda-izquierda)  -> ROTACION SIMPLE A LA DERECHA
       FE = +2 y el hijo izquierdo tiene FE >= 0

              [30]                [20]
              /        ->         /    \
           [20]                [10]    [30]
           /
        [10]

   Caso RR (derecha-derecha)      -> ROTACION SIMPLE A LA IZQUIERDA
       FE = -2 y el hijo derecho tiene FE <= 0

           [10]                    [20]
              \        ->          /    \
             [20]               [10]    [30]
                \
               [30]

   Caso LR (izquierda-derecha)    -> ROTACION DOBLE IZQUIERDA-DERECHA
       FE = +2 y el hijo izquierdo tiene FE < 0
       (primero se rota el hijo a la izquierda y luego la raiz a la derecha)

              [30]                [30]                 [20]
              /        ->         /         ->        /    \
           [10]                 [20]                [10]   [30]
              \                /
             [20]            [10]

   Caso RL (derecha-izquierda)    -> ROTACION DOBLE DERECHA-IZQUIERDA
       FE = -2 y el hijo derecho tiene FE > 0
       (primero se rota el hijo a la derecha y luego la raiz a la izquierda)

           [10]                   [10]                    [20]
              \        ->            \          ->       /    \
             [30]                   [20]             [10]   [30]
             /                         \
           [20]                         [30]

   REGLA PARA ELEGIR LA ROTACION
       FE > +1  ->  desequilibrio a la IZQUIERDA
                    si hijo_izq.FE >= 0  -> simple derecha   (LL)
                    si hijo_izq.FE <  0  -> doble izq-der    (LR)
       FE < -1  ->  desequilibrio a la DERECHA
                    si hijo_der.FE <= 0  -> simple izquierda (RR)
                    si hijo_der.FE >  0  -> doble der-izq    (RL)

   Metodos: insertar, borrar, buscar, minimo, maximo,
            preOrden, inOrden, postOrden, nivelOrden,
            altura, contarNodos, estaVacia, limpiar,
            factorEquilibrio, esAVL, validar, mostrarArbol,
            y las 4 rotaciones (publicas para poder estudiarlas).
   ========================================================================== */

#include <iostream>

// ===========================================================================
//  Nodo del arbol AVL: guarda su propia altura
// ===========================================================================
template <typename T>
class NodoAVL {
public:
    T dato;
    NodoAVL<T>* izquierda;
    NodoAVL<T>* derecha;
    int altura;                       // 1 = hoja, 0 = nodo nulo

    NodoAVL(T valor)
        : dato(valor), izquierda(nullptr), derecha(nullptr), altura(1) {}
};

// ===========================================================================
//  Arbol AVL
// ===========================================================================
template <typename T>
class AVL {
private:
    NodoAVL<T>* raiz;

    // ------------------------------------------------------------------
    //  Altura y factor de equilibrio
    // ------------------------------------------------------------------
    static int alturaDe(NodoAVL<T>* nodo) {
        return nodo == nullptr ? 0 : nodo->altura;
    }

    static void actualizarAltura(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        int izq = alturaDe(nodo->izquierda);
        int der = alturaDe(nodo->derecha);
        nodo->altura = 1 + (izq > der ? izq : der);
    }

    static int factorDe(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return 0;
        return alturaDe(nodo->izquierda) - alturaDe(nodo->derecha);
    }

public:
    AVL() : raiz(nullptr) {}

    // Destruir en POST-ORDEN: primero los hijos, despues el padre.
    ~AVL() { destruir(raiz); }

    static void destruir(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return;
        destruir(nodo->izquierda);
        destruir(nodo->derecha);
        delete nodo;
    }

    // =====================================================================
    //  LAS 4 ROTACIONES
    //  Devuelven la NUEVA raiz del subarbol ya balanceado.
    // =====================================================================

    // ---------------------------------------------------------------------
    //  ROTACION SIMPLE A LA DERECHA (caso LL)
    //
    /*        y                      x
             / \                    / \
            x   C      ->          A   y
           / \                        / \
          A   B                      B   C
    */
    //
    //  Los subarboles NO se recrean: solo se mueven 3 punteros.
    // ---------------------------------------------------------------------
    static NodoAVL<T>* rotacionDerecha(NodoAVL<T>* y) {
        NodoAVL<T>* x  = y->izquierda;      // x sera la nueva raiz
        NodoAVL<T>* B  = x->derecha;        // B cambia de padre

        x->derecha   = y;
        y->izquierda = B;

        actualizarAltura(y);                // primero el que quedo abajo
        actualizarAltura(x);                // despues el que subio
        return x;
    }

    // ---------------------------------------------------------------------
    //  ROTACION SIMPLE A LA IZQUIERDA (caso RR)
    //
    /*      x                          y
           / \                        / \
          A   y          ->          x   C
             / \                    / \
            B   C                  A   B
    */
    // ---------------------------------------------------------------------
    static NodoAVL<T>* rotacionIzquierda(NodoAVL<T>* x) {
        NodoAVL<T>* y  = x->derecha;        // y sera la nueva raiz
        NodoAVL<T>* B  = y->izquierda;      // B cambia de padre

        y->izquierda = x;
        x->derecha   = B;

        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    // ---------------------------------------------------------------------
    //  ROTACION DOBLE IZQUIERDA-DERECHA (caso LR)
    //
    /*     z              z                 y
         / \            / \               / \
        x   D   ->     y   D     ->      x   z
       / \            / \               / \ / \
      A   y          x   C             A  B C  D
         / \        / \
        B   C      A   B
    */
    //
    //  Paso 1: rotacion IZQUIERDA sobre el hijo izquierdo (x).
    //  Paso 2: rotacion DERECHA  sobre la raiz z.
    // ---------------------------------------------------------------------
    static NodoAVL<T>* rotacionIzquierdaDerecha(NodoAVL<T>* z) {
        z->izquierda = rotacionIzquierda(z->izquierda);   // paso 1: LR
        return rotacionDerecha(z);                        // paso 2: simple der
    }

    // ---------------------------------------------------------------------
    //  ROTACION DOBLE DERECHA-IZQUIERDA (caso RL)
    //
    /*   x              x                 y
        / \            / \               / \
       A   z    ->    A   y      ->     x   z
          / \            / \           / \ / \
         y   D          B   z         A  B C  D
        / \                / \
       B   C              C   D
    */
    //
    //  Paso 1: rotacion DERECHA sobre el hijo derecho (z).
    //  Paso 2: rotacion IZQUIERDA sobre la raiz x.
    // ---------------------------------------------------------------------
    static NodoAVL<T>* rotacionDerechaIzquierda(NodoAVL<T>* x) {
        x->derecha = rotacionDerecha(x->derecha);         // paso 1: RL
        return rotacionIzquierda(x);                      // paso 2: simple izq
    }

private:
    // =====================================================================
    //  REBALANCEAR: se llama al volver de la recursion de insertar/borrar
    // =====================================================================
    static NodoAVL<T>* rebalancear(NodoAVL<T>* nodo) {
        actualizarAltura(nodo);
        int fe = factorDe(nodo);

        if (fe > 1) {                                     // cargado a la izquierda
            if (factorDe(nodo->izquierda) < 0)
                return rotacionIzquierdaDerecha(nodo);    // caso LR
            return rotacionDerecha(nodo);                 // caso LL
        }

        if (fe < -1) {                                    // cargado a la derecha
            if (factorDe(nodo->derecha) > 0)
                return rotacionDerechaIzquierda(nodo);    // caso RL
            return rotacionIzquierda(nodo);               // caso RR
        }

        return nodo;                                      // ya esta balanceado
    }

    // =====================================================================
    //  INSERTAR
    // =====================================================================
    static NodoAVL<T>* insertarEn(NodoAVL<T>* nodo, T valor) {
        if (nodo == nullptr) return new NodoAVL<T>(valor);   // hueco encontrado

        if (valor < nodo->dato)
            nodo->izquierda = insertarEn(nodo->izquierda, valor);
        else if (valor > nodo->dato)
            nodo->derecha = insertarEn(nodo->derecha, valor);
        else
            return nodo;                                     // sin duplicados

        return rebalancear(nodo);      // al subir, repara si hace falta
    }

    // =====================================================================
    //  BORRAR: los mismos 3 casos del ABB + rebalanceo al volver
    // =====================================================================
    static NodoAVL<T>* minimoDe(NodoAVL<T>* nodo) {
        while (nodo != nullptr && nodo->izquierda != nullptr)
            nodo = nodo->izquierda;
        return nodo;
    }

    static NodoAVL<T>* borrarEn(NodoAVL<T>* nodo, T valor) {
        if (nodo == nullptr) return nullptr;

        if (valor < nodo->dato) {
            nodo->izquierda = borrarEn(nodo->izquierda, valor);
        } else if (valor > nodo->dato) {
            nodo->derecha = borrarEn(nodo->derecha, valor);
        } else {
            // caso 1 (hoja) y caso 2 (un hijo)
            if (nodo->izquierda == nullptr || nodo->derecha == nullptr) {
                NodoAVL<T>* hijo = nodo->izquierda != nullptr
                                 ? nodo->izquierda
                                 : nodo->derecha;
                delete nodo;
                return hijo;          // el hijo ocupa su lugar
            }

            // caso 3: dos hijos -> se sube el sucesor in-orden
            NodoAVL<T>* sucesor = minimoDe(nodo->derecha);
            nodo->dato = sucesor->dato;
            nodo->derecha = borrarEn(nodo->derecha, sucesor->dato);
        }

        return rebalancear(nodo);
    }

public:
    void insertar(T valor) { raiz = insertarEn(raiz, valor); }
    void borrar(T valor)   { raiz = borrarEn(raiz, valor); }

    // Inserta SIN balancear. Solo para experimentar con las rotaciones.
    // No usar en un AVL real: puede dejarlo desbalanceado.
    void insertarSinBalancear(T valor) {
        raiz = insertarSinBalancearEn(raiz, valor);
    }

private:
    static NodoAVL<T>* insertarSinBalancearEn(NodoAVL<T>* nodo, T valor) {
        if (nodo == nullptr) return new NodoAVL<T>(valor);
        if (valor < nodo->dato)
            nodo->izquierda = insertarSinBalancearEn(nodo->izquierda, valor);
        else if (valor > nodo->dato)
            nodo->derecha = insertarSinBalancearEn(nodo->derecha, valor);
        actualizarAltura(nodo);
        return nodo;
    }

public:
    void fijarRaiz(NodoAVL<T>* nuevaRaiz) { raiz = nuevaRaiz; }

    // =====================================================================
    //  BUSCAR
    // =====================================================================
    bool buscar(T valor) const {
        NodoAVL<T>* actual = raiz;
        while (actual != nullptr) {
            if      (valor == actual->dato) return true;
            else if (valor <  actual->dato) actual = actual->izquierda;
            else                            actual = actual->derecha;
        }
        return false;
    }

    bool contiene(T valor) const { return buscar(valor); }

    // =====================================================================
    //  RECORRIDOS
    // =====================================================================
    void preOrden(NodoAVL<T>* nodo) const {
        if (nodo == nullptr) return;
        std::cout << nodo->dato << " ";
        preOrden(nodo->izquierda);
        preOrden(nodo->derecha);
    }

    void inOrden(NodoAVL<T>* nodo) const {
        if (nodo == nullptr) return;
        inOrden(nodo->izquierda);
        std::cout << nodo->dato << " ";
        inOrden(nodo->derecha);
    }

    void postOrden(NodoAVL<T>* nodo) const {
        if (nodo == nullptr) return;
        postOrden(nodo->izquierda);
        postOrden(nodo->derecha);
        std::cout << nodo->dato << " ";
    }

    // Recorrido por niveles. Se usa una cola circular con arreglo fijo
    // del tamano del arbol para no depender de <queue>.
    void nivelOrden() const {
        int total = contarNodos();
        if (total == 0) return;

        NodoAVL<T>** cola = new NodoAVL<T>*[total];
        int frente = 0, fin = 0;
        cola[fin++] = raiz;

        while (frente < fin) {
            NodoAVL<T>* nodo = cola[frente++];
            std::cout << nodo->dato << " ";
            if (nodo->izquierda != nullptr) cola[fin++] = nodo->izquierda;
            if (nodo->derecha  != nullptr) cola[fin++] = nodo->derecha;
        }
        delete[] cola;
    }

    // =====================================================================
    //  MEDIDAS
    // =====================================================================
    int altura(NodoAVL<T>* nodo) const {
        if (nodo == nullptr) return 0;
        int izq = altura(nodo->izquierda);
        int der = altura(nodo->derecha);
        return 1 + (izq > der ? izq : der);
    }

    int contarNodos(NodoAVL<T>* nodo) const {
        if (nodo == nullptr) return 0;
        return 1 + contarNodos(nodo->izquierda) + contarNodos(nodo->derecha);
    }

    int altura() const       { return alturaDe(raiz); }
    int contarNodos() const  { return contarNodos(raiz); }
    bool estaVacia() const   { return raiz == nullptr; }

    T minimo() const {
        if (raiz == nullptr) return T();
        NodoAVL<T>* actual = raiz;
        while (actual->izquierda != nullptr) actual = actual->izquierda;
        return actual->dato;
    }

    T maximo() const {
        if (raiz == nullptr) return T();
        NodoAVL<T>* actual = raiz;
        while (actual->derecha != nullptr) actual = actual->derecha;
        return actual->dato;
    }

    int factorEquilibrio() const { return factorDe(raiz); }

    // =====================================================================
    //  VALIDACION: comprueba ABB + balance + alturas correctas
    // =====================================================================
    static bool esABB(NodoAVL<T>* nodo, const T* menor, const T* mayor) {
        if (nodo == nullptr) return true;
        if (menor != nullptr && nodo->dato <= *menor) return false;
        if (mayor != nullptr && nodo->dato >= *mayor) return false;
        return esABB(nodo->izquierda, menor, &nodo->dato) &&
               esABB(nodo->derecha, &nodo->dato, mayor);
    }

    static bool esAVL(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return true;
        int fe = factorDe(nodo);
        if (fe < -1 || fe > 1) return false;
        return esAVL(nodo->izquierda) && esAVL(nodo->derecha);
    }

    static bool alturasCorrectas(NodoAVL<T>* nodo) {
        if (nodo == nullptr) return true;
        int izq = alturaDe(nodo->izquierda);
        int der = alturaDe(nodo->derecha);
        if (nodo->altura != 1 + (izq > der ? izq : der)) return false;
        return alturasCorrectas(nodo->izquierda) &&
               alturasCorrectas(nodo->derecha);
    }

    bool validar() const {
        return esABB(raiz, nullptr, nullptr) &&
               esAVL(raiz) &&
               alturasCorrectas(raiz);
    }

    // =====================================================================
    //  MOSTRAR
    // =====================================================================
    static void mostrarDesde(NodoAVL<T>* nodo, int nivel = 0) {
        if (nodo == nullptr) return;
        mostrarDesde(nodo->derecha, nivel + 1);          // derecha arriba
        for (int i = 0; i < nivel; ++i) std::cout << "        ";
        std::cout << nodo->dato << " (FE=" << factorDe(nodo) << ")\n";
        mostrarDesde(nodo->izquierda, nivel + 1);         // izquierda abajo
    }

    void mostrarArbol() const {
        if (raiz == nullptr) { std::cout << "   (arbol vacio)\n"; return; }
        mostrarDesde(raiz);
    }

    NodoAVL<T>* obtenerRaiz() const { return raiz; }

    void limpiar() { destruir(raiz); raiz = nullptr; }

    void mostrarInOrden(const char* etiqueta = "") const {
        std::cout << etiqueta;
        inOrden(raiz);
        std::cout << "\n";
    }
};

// ===========================================================================
//  MAIN DE PRUEBA
// ===========================================================================
int main() {
    std::cout << "=== PLANTILLA 11: arbol AVL ===\n\n";

    // -----------------------------------------------------------------
    // 1) ROTACION SIMPLE A LA DERECHA (caso LL)
    // -----------------------------------------------------------------
    std::cout << "1) CASO LL -> rotacion simple a la DERECHA\n";
    std::cout << "   insertar 30, 20, 10 provoca el desequilibrio:\n\n";
    AVL<int> ll;
    ll.insertarSinBalancear(30);
    ll.insertarSinBalancear(20);
    ll.insertarSinBalancear(10);
    std::cout << "   ANTES (raiz 30, FE=+2):\n";
    ll.mostrarArbol();
    ll.fijarRaiz(AVL<int>::rotacionDerecha(ll.obtenerRaiz()));
    std::cout << "   DESPUES (raiz 20, FE=0):\n";
    ll.mostrarArbol();
    std::cout << "\n";

    // -----------------------------------------------------------------
    // 2) ROTACION SIMPLE A LA IZQUIERDA (caso RR)
    // -----------------------------------------------------------------
    std::cout << "2) CASO RR -> rotacion simple a la IZQUIERDA\n\n";
    AVL<int> rr;
    rr.insertarSinBalancear(10);
    rr.insertarSinBalancear(20);
    rr.insertarSinBalancear(30);
    std::cout << "   ANTES (raiz 10, FE=-2):\n";
    rr.mostrarArbol();
    rr.fijarRaiz(AVL<int>::rotacionIzquierda(rr.obtenerRaiz()));
    std::cout << "   DESPUES (raiz 20, FE=0):\n";
    rr.mostrarArbol();
    std::cout << "\n";

    // -----------------------------------------------------------------
    // 3) ROTACION DOBLE IZQUIERDA-DERECHA (caso LR)
    // -----------------------------------------------------------------
    std::cout << "3) CASO LR -> rotacion doble IZQUIERDA-DERECHA\n\n";
    AVL<int> lr;
    lr.insertarSinBalancear(30);
    lr.insertarSinBalancear(10);
    lr.insertarSinBalancear(20);
    std::cout << "   ANTES (raiz 30, FE=+2, hijo izq FE=-1):\n";
    lr.mostrarArbol();
    lr.fijarRaiz(AVL<int>::rotacionIzquierdaDerecha(lr.obtenerRaiz()));
    std::cout << "   DESPUES (raiz 20, FE=0):\n";
    lr.mostrarArbol();
    std::cout << "\n";

    // -----------------------------------------------------------------
    // 4) ROTACION DOBLE DERECHA-IZQUIERDA (caso RL)
    // -----------------------------------------------------------------
    std::cout << "4) CASO RL -> rotacion doble DERECHA-IZQUIERDA\n\n";
    AVL<int> rl;
    rl.insertarSinBalancear(10);
    rl.insertarSinBalancear(30);
    rl.insertarSinBalancear(20);
    std::cout << "   ANTES (raiz 10, FE=-2, hijo der FE=+1):\n";
    rl.mostrarArbol();
    rl.fijarRaiz(AVL<int>::rotacionDerechaIzquierda(rl.obtenerRaiz()));
    std::cout << "   DESPUES (raiz 20, FE=0):\n";
    rl.mostrarArbol();
    std::cout << "\n";

    // -----------------------------------------------------------------
    // 5) INSERCION AUTOMATICA: el AVL se balancea solo
    // -----------------------------------------------------------------
    std::cout << "5) Insercion automatica: 1..10 en orden (el ABB degeneraria)\n\n";
    AVL<int> arbol;
    for (int v = 1; v <= 10; ++v) arbol.insertar(v);

    std::cout << "   Altura = " << arbol.altura()
              << "  (un ABB con 1..10 tendria altura 10)\n";
    std::cout << "   Nodos  = " << arbol.contarNodos()
              << "  FE raiz = " << arbol.factorEquilibrio() << "\n";
    std::cout << "   es AVL valido = " << std::boolalpha << arbol.validar() << "\n\n";

    std::cout << "   Arbol resultante (derecha arriba, izquierda abajo):\n";
    arbol.mostrarArbol();
    std::cout << "\n";

    std::cout << "   in-orden (siempre ordenado): ";
    arbol.inOrden(arbol.obtenerRaiz());
    std::cout << "\n   pre-orden:                  ";
    arbol.preOrden(arbol.obtenerRaiz());
    std::cout << "\n   post-orden:                 ";
    arbol.postOrden(arbol.obtenerRaiz());
    std::cout << "\n   por niveles:                ";
    arbol.nivelOrden();
    std::cout << "\n\n";

    // -----------------------------------------------------------------
    // 6) BORRADO CON REBALANCEO
    // -----------------------------------------------------------------
    std::cout << "6) Borrado y rebalanceo automatico\n";
    std::cout << "   borrar 1, 2, 3, 4 del AVL anterior\n\n";
    for (int v = 1; v <= 4; ++v) arbol.borrar(v);

    std::cout << "   Altura = " << arbol.altura()
              << "  Nodos = " << arbol.contarNodos()
              << "  FE raiz = " << arbol.factorEquilibrio() << "\n";
    std::cout << "   es AVL valido = " << arbol.validar() << "\n";
    arbol.mostrarInOrden("   in-orden: ");
    std::cout << "   minimo = " << arbol.minimo()
              << "  maximo = " << arbol.maximo() << "\n";
    std::cout << "   buscar(7) = " << arbol.buscar(7)
              << "  buscar(99) = " << arbol.buscar(99) << "\n\n";

    // -----------------------------------------------------------------
    // 7) COMPARACION CON UN ABB NORMAL
    // -----------------------------------------------------------------
    std::cout << "7) Por que sirve el AVL\n";
    std::cout << "   Un ABB con 1..10 insertado en orden queda como una lista\n";
    std::cout << "   y buscar cuesta O(n). El AVL mantiene altura logaritmica:\n";
    std::cout << "   altura AVL(" << arbol.contarNodos()
              << " nodos) = " << arbol.altura() << "\n";
    std::cout << "   altura ideal ~ ceil(log2(10+1)) = 4\n\n";

    // -----------------------------------------------------------------
    // 8) CASOS LIMITE
    // -----------------------------------------------------------------
    std::cout << "8) Casos limite\n";
    AVL<int> vacio;
    std::cout << "   vacio: altura = " << vacio.altura()
              << "  nodos = " << vacio.contarNodos()
              << "  buscar(1) = " << vacio.buscar(1) << "\n";
    vacio.borrar(5);
    std::cout << "   borrar en vacio no rompe nada\n";

    AVL<int> unico;
    unico.insertar(42);
    unico.insertar(42);              // duplicado: se ignora
    std::cout << "   un solo nodo (y duplicado ignorado): nodos = "
              << unico.contarNodos() << "  altura = " << unico.altura() << "\n";
    unico.borrar(42);
    std::cout << "   tras borrar la raiz: estaVacia = " << unico.estaVacia() << "\n\n";

    AVL<int> duplicados;
    for (int v : {5, 5, 5, 3, 3, 7, 7, 7}) duplicados.insertar(v);
    duplicados.mostrarInOrden("   insertando 5,5,5,3,3,7,7,7 -> in-orden: ");
    std::cout << "   nodos = " << duplicados.contarNodos() << "\n\n";

    std::cout << "Fin de la plantilla.\n";
    return 0;
}
