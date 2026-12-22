/* ============================================================================
   PLANTILLA 12 - Arbol binario general (NO ordenado)
   Archivo : 12_arbol_binario.cpp

   Librerias: SOLO <iostream>. Nada de stack, queue, vector ni assert.

   DIFERENCIA CON EL ABB (plantilla 07)
   ----------------------------------------------------------------------
   - En el ABB los datos estan ordenados: izquierda < raiz < derecha.
   - En un arbol binario GENERAL no hay orden: un valor puede ir a cualquier
     lado. Sirve para representar jerarquias (expresiones, organigramas,
     arboles genealogicos, DOM, etc.).
   - Como no hay orden, BUSCAR es O(n): hay que revisar todos los nodos.

   ESTRUCTURA
                 [ 1 ]
                /     \
            [ 2 ]     [ 3 ]
            /   \     /   \
         [ 4 ] [ 5 ] [ 6 ] [ 7 ]

   Metodos: insertarPorNiveles, insertarHijo,
            preOrden, inOrden, postOrden, porNiveles,
            altura, contarNodos, contarHojas, contarConUnHijo,
            esLleno, esCompleto, esPerfecto, esBalanceado,
            espejo, copiar (constructor copia y operator=), igualA,
            buscar, contiene, minimo, maximo,
            caminoHasta, ancestroComunMasBajo, diametro,
            destruir, limpiar, estaVacia, mostrarAcostado, obtenerRaiz
   ========================================================================== */

#include <iostream>

// ---------------------------------------------------------------------------
// Nodo
// ---------------------------------------------------------------------------
template <typename T>
class NodoBinario {
public:
    T dato;
    NodoBinario<T>* izquierda;
    NodoBinario<T>* derecha;

    NodoBinario(T valor)
        : dato(valor), izquierda(nullptr), derecha(nullptr) {}
};

// ---------------------------------------------------------------------------
// Arbol binario general
// ---------------------------------------------------------------------------
template <typename T>
class ArbolBinario {
private:
    NodoBinario<T>* raiz;

    // ===================== AUXILIARES RECURSIVOS ==========================

    static void destruir(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return;
        destruir(nodo->izquierda);      // POST-ORDEN: primero los hijos
        destruir(nodo->derecha);
        delete nodo;
    }

    static NodoBinario<T>* copiar(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return nullptr;
        NodoBinario<T>* nuevo = new NodoBinario<T>(nodo->dato);
        nuevo->izquierda = copiar(nodo->izquierda);
        nuevo->derecha   = copiar(nodo->derecha);
        return nuevo;
    }

    static void preOrdenEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return;
        std::cout << nodo->dato << " ";
        preOrdenEn(nodo->izquierda);
        preOrdenEn(nodo->derecha);
    }

    static void inOrdenEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return;
        inOrdenEn(nodo->izquierda);
        std::cout << nodo->dato << " ";
        inOrdenEn(nodo->derecha);
    }

    static void postOrdenEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return;
        postOrdenEn(nodo->izquierda);
        postOrdenEn(nodo->derecha);
        std::cout << nodo->dato << " ";
    }

    static int alturaEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return 0;
        int izq = alturaEn(nodo->izquierda);
        int der = alturaEn(nodo->derecha);
        return 1 + (izq > der ? izq : der);
    }

    static int contarNodosEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return 0;
        return 1 + contarNodosEn(nodo->izquierda) + contarNodosEn(nodo->derecha);
    }

    static int contarHojasEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return 0;
        if (nodo->izquierda == nullptr && nodo->derecha == nullptr) return 1;
        return contarHojasEn(nodo->izquierda) + contarHojasEn(nodo->derecha);
    }

    static int contarConUnHijoEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return 0;
        bool soloIzq = (nodo->izquierda != nullptr && nodo->derecha == nullptr);
        bool soloDer = (nodo->izquierda == nullptr && nodo->derecha != nullptr);
        int aquel = (soloIzq || soloDer) ? 1 : 0;
        return aquel + contarConUnHijoEn(nodo->izquierda)
                     + contarConUnHijoEn(nodo->derecha);
    }

    // LLENO: cada nodo tiene 0 o 2 hijos (nunca exactamente 1).
    static bool esLlenoEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return true;
        if (nodo->izquierda == nullptr && nodo->derecha == nullptr) return true;
        if (nodo->izquierda == nullptr || nodo->derecha == nullptr) return false;
        return esLlenoEn(nodo->izquierda) && esLlenoEn(nodo->derecha);
    }

    // COMPLETO: todos los niveles llenos menos el ultimo, y ese se llena
    // de izquierda a derecha. Se comprueba con el indice de arreglo:
    //   hijo izquierdo = 2*i + 1, hijo derecho = 2*i + 2
    static bool esCompletoEn(NodoBinario<T>* nodo, int indice, int total) {
        if (nodo == nullptr) return true;
        if (indice >= total) return false;    // hay un hueco antes del final
        return esCompletoEn(nodo->izquierda, 2 * indice + 1, total) &&
               esCompletoEn(nodo->derecha,   2 * indice + 2, total);
    }

    // PERFECTO: lleno y todas las hojas en el mismo nivel.
    static bool esPerfectoEn(NodoBinario<T>* nodo, int nivel, int& nivelHoja) {
        if (nodo == nullptr) return true;
        if (nodo->izquierda == nullptr && nodo->derecha == nullptr) {
            if (nivelHoja == -1) nivelHoja = nivel;
            return nivel == nivelHoja;
        }
        if (nodo->izquierda == nullptr || nodo->derecha == nullptr) return false;
        return esPerfectoEn(nodo->izquierda, nivel + 1, nivelHoja) &&
               esPerfectoEn(nodo->derecha,   nivel + 1, nivelHoja);
    }

    // BALANCEADO: en todo nodo, las alturas de sus dos subarboles difieren
    // como maximo en 1.
    static bool esBalanceadoEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return true;
        int izq = alturaEn(nodo->izquierda);
        int der = alturaEn(nodo->derecha);
        if (izq - der > 1 || der - izq > 1) return false;
        return esBalanceadoEn(nodo->izquierda) && esBalanceadoEn(nodo->derecha);
    }

    static void espejoEn(NodoBinario<T>* nodo) {
        if (nodo == nullptr) return;
        NodoBinario<T>* temporal = nodo->izquierda;
        nodo->izquierda = nodo->derecha;
        nodo->derecha = temporal;
        espejoEn(nodo->izquierda);
        espejoEn(nodo->derecha);
    }

    static bool sonIgualesEn(NodoBinario<T>* a, NodoBinario<T>* b) {
        if (a == nullptr && b == nullptr) return true;
        if (a == nullptr || b == nullptr) return false;
        return a->dato == b->dato &&
               sonIgualesEn(a->izquierda, b->izquierda) &&
               sonIgualesEn(a->derecha, b->derecha);
    }

    static bool buscarEn(NodoBinario<T>* nodo, T valor) {
        if (nodo == nullptr) return false;
        if (nodo->dato == valor) return true;
        return buscarEn(nodo->izquierda, valor) || buscarEn(nodo->derecha, valor);
    }

    static NodoBinario<T>* buscarNodoEn(NodoBinario<T>* nodo, T valor) {
        if (nodo == nullptr) return nullptr;
        if (nodo->dato == valor) return nodo;
        NodoBinario<T>* encontrado = buscarNodoEn(nodo->izquierda, valor);
        if (encontrado != nullptr) return encontrado;
        return buscarNodoEn(nodo->derecha, valor);
    }

    static void minimoEn(NodoBinario<T>* nodo, T& resultado) {
        if (nodo == nullptr) return;
        if (nodo->dato < resultado) resultado = nodo->dato;
        minimoEn(nodo->izquierda, resultado);
        minimoEn(nodo->derecha, resultado);
    }

    static void maximoEn(NodoBinario<T>* nodo, T& resultado) {
        if (nodo == nullptr) return;
        if (nodo->dato > resultado) resultado = nodo->dato;
        maximoEn(nodo->izquierda, resultado);
        maximoEn(nodo->derecha, resultado);
    }

    // Guarda en `camino` los nodos desde la raiz hasta el valor.
    static bool caminoEn(NodoBinario<T>* nodo, T valor,
                         NodoBinario<T>** camino, int& largo) {
        if (nodo == nullptr) return false;
        camino[largo++] = nodo;
        if (nodo->dato == valor) return true;
        if (caminoEn(nodo->izquierda, valor, camino, largo)) return true;
        if (caminoEn(nodo->derecha, valor, camino, largo)) return true;
        largo--;                     // este nodo no forma parte del camino
        return false;
    }

    static NodoBinario<T>* lcaEn(NodoBinario<T>* nodo, T a, T b) {
        if (nodo == nullptr) return nullptr;
        if (nodo->dato == a || nodo->dato == b) return nodo;
        NodoBinario<T>* izq = lcaEn(nodo->izquierda, a, b);
        NodoBinario<T>* der = lcaEn(nodo->derecha, a, b);
        if (izq != nullptr && der != nullptr) return nodo;   // se separan aqui
        return izq != nullptr ? izq : der;
    }

    static int mayor(int a, int b) { return a > b ? a : b; }

    // Calcula la altura del subarbol y el diametro en una sola pasada.
    static int diametroEn(NodoBinario<T>* nodo, int& alturaSalida) {
        if (nodo == nullptr) { alturaSalida = 0; return 0; }
        int alturaIzq = 0;
        int alturaDer = 0;
        int diametroIzq = diametroEn(nodo->izquierda, alturaIzq);
        int diametroDer = diametroEn(nodo->derecha, alturaDer);
        alturaSalida = 1 + mayor(alturaIzq, alturaDer);
        // Diametro en ARISTAS: un nodo solo mide 0, dos nodos miden 1.
        int pasaPorNodo = alturaIzq + alturaDer;   // camino mas largo que cruza
        return mayor(pasaPorNodo, mayor(diametroIzq, diametroDer));
    }

    static void mostrarAcostadoEn(NodoBinario<T>* nodo, int nivel) {
        if (nodo == nullptr) return;
        mostrarAcostadoEn(nodo->derecha, nivel + 1);   // derecha arriba
        for (int i = 0; i < nivel; i++) std::cout << "        ";
        std::cout << nodo->dato << "\n";
        mostrarAcostadoEn(nodo->izquierda, nivel + 1); // izquierda abajo
    }

public:
    ArbolBinario() : raiz(nullptr) {}

    // Copia PROFUNDA: cada arbol tiene sus propios nodos.
    ArbolBinario(const ArbolBinario& otra) : raiz(nullptr) {
        raiz = copiar(otra.raiz);
    }

    ArbolBinario& operator=(const ArbolBinario& otra) {
        if (this != &otra) {
            destruir(raiz);
            raiz = copiar(otra.raiz);
        }
        return *this;
    }

    ~ArbolBinario() { destruir(raiz); }

    // ===================== INSERCION =====================================

    // Inserta en el primer hueco recorriendo por niveles (BFS). Asi, al
    // insertar 1..n, el arbol queda completo. O(n) por insercion.
    void insertarPorNiveles(T valor) {
        NodoBinario<T>* nuevo = new NodoBinario<T>(valor);
        if (raiz == nullptr) { raiz = nuevo; return; }

        int capacidad = contarNodosEn(raiz) + 2;
        NodoBinario<T>** cola = new NodoBinario<T>*[capacidad];
        int frente = 0;
        int fin = 0;
        cola[fin++] = raiz;

        while (frente < fin) {
            NodoBinario<T>* actual = cola[frente++];

            if (actual->izquierda == nullptr) {
                actual->izquierda = nuevo;
                break;
            }
            cola[fin++] = actual->izquierda;

            if (actual->derecha == nullptr) {
                actual->derecha = nuevo;
                break;
            }
            cola[fin++] = actual->derecha;
        }

        delete[] cola;
    }

    // Inserta como hijo de un nodo existente. Sirve para armar formas
    // arbitrarias (arboles torcidos, con huecos, etc.).
    bool insertarHijo(T padre, T valor, bool aLaIzquierda) {
        NodoBinario<T>* encontrado = buscarNodoEn(raiz, padre);
        if (encontrado == nullptr) return false;

        if (aLaIzquierda) {
            if (encontrado->izquierda != nullptr) return false;
            encontrado->izquierda = new NodoBinario<T>(valor);
        } else {
            if (encontrado->derecha != nullptr) return false;
            encontrado->derecha = new NodoBinario<T>(valor);
        }
        return true;
    }

    // ===================== RECORRIDOS ====================================

    void mostrarPreOrden(const char* etiqueta = "") const {
        std::cout << etiqueta; preOrdenEn(raiz); std::cout << "\n";
    }
    void mostrarInOrden(const char* etiqueta = "") const {
        std::cout << etiqueta; inOrdenEn(raiz); std::cout << "\n";
    }
    void mostrarPostOrden(const char* etiqueta = "") const {
        std::cout << etiqueta; postOrdenEn(raiz); std::cout << "\n";
    }

    void porNiveles(const char* etiqueta = "") const {
        std::cout << etiqueta;
        if (raiz == nullptr) { std::cout << "(vacio)\n"; return; }

        int capacidad = contarNodosEn(raiz) + 1;
        NodoBinario<T>** cola = new NodoBinario<T>*[capacidad];
        int frente = 0;
        int fin = 0;
        cola[fin++] = raiz;

        while (frente < fin) {
            NodoBinario<T>* actual = cola[frente++];
            std::cout << actual->dato << " ";
            if (actual->izquierda != nullptr) cola[fin++] = actual->izquierda;
            if (actual->derecha != nullptr)   cola[fin++] = actual->derecha;
        }

        delete[] cola;
        std::cout << "\n";
    }

    // ===================== MEDIDAS Y FORMAS ==============================

    int altura() const { return alturaEn(raiz); }
    int contarNodos() const { return contarNodosEn(raiz); }
    int contarHojas() const { return contarHojasEn(raiz); }
    int contarConUnHijo() const { return contarConUnHijoEn(raiz); }

    bool esLleno() const { return esLlenoEn(raiz); }
    bool esCompleto() const { return esCompletoEn(raiz, 0, contarNodosEn(raiz)); }
    bool esPerfecto() const {
        int nivelHoja = -1;
        return esPerfectoEn(raiz, 0, nivelHoja);
    }
    bool esBalanceado() const { return esBalanceadoEn(raiz); }

    bool estaVacia() const { return raiz == nullptr; }

    // ===================== TRANSFORMAR / COMPARAR ========================

    void espejo() { espejoEn(raiz); }

    bool igualA(const ArbolBinario& otra) const {
        return sonIgualesEn(raiz, otra.raiz);
    }

    // ===================== CONSULTAS =====================================

    bool buscar(T valor) const { return buscarEn(raiz, valor); }
    bool contiene(T valor) const { return buscar(valor); }

    T minimo() const {
        if (raiz == nullptr) return T();
        T resultado = raiz->dato;
        minimoEn(raiz, resultado);
        return resultado;
    }

    T maximo() const {
        if (raiz == nullptr) return T();
        T resultado = raiz->dato;
        maximoEn(raiz, resultado);
        return resultado;
    }

    // Camino raiz -> valor (incluye el valor). `salida` debe tener espacio.
    bool caminoHasta(T valor, T salida[], int& largo) const {
        NodoBinario<T>** camino = new NodoBinario<T>*[contarNodosEn(raiz) + 1];
        int n = 0;
        bool encontrado = caminoEn(raiz, valor, camino, n);

        if (encontrado) {
            for (int i = 0; i < n; i++) salida[i] = camino[i]->dato;
        }
        largo = encontrado ? n : 0;
        delete[] camino;
        return encontrado;
    }

    T ancestroComunMasBajo(T a, T b) const {
        NodoBinario<T>* nodo = lcaEn(raiz, a, b);
        return nodo != nullptr ? nodo->dato : T();
    }

    // Diametro: cantidad de ARISTAS del camino mas largo entre dos nodos.
    int diametro() const {
        int alturaSalida = 0;
        return diametroEn(raiz, alturaSalida);
    }

    // ===================== MOSTRAR / LIMPIAR =============================

    void mostrarAcostado() const {
        if (raiz == nullptr) { std::cout << "   (arbol vacio)\n"; return; }
        mostrarAcostadoEn(raiz, 0);
    }

    void limpiar() { destruir(raiz); raiz = nullptr; }

    NodoBinario<T>* obtenerRaiz() const { return raiz; }
};

// ---------------------------------------------------------------------------
int main() {
    std::cout << "=== PLANTILLA 12: arbol binario general ===\n\n";

    // --- 1) Armar un arbol completo insertando por niveles ------------------
    std::cout << "1) Insertar 1..7 por niveles -> arbol completo\n\n";
    std::cout << "                 [1]\n";
    std::cout << "               /     \\\n";
    std::cout << "           [2]         [3]\n";
    std::cout << "          /   \\       /   \\\n";
    std::cout << "       [4]   [5]   [6]   [7]\n\n";

    ArbolBinario<int> arbol;
    for (int v = 1; v <= 7; v++) arbol.insertarPorNiveles(v);
    arbol.mostrarAcostado();
    std::cout << "\n";

    // --- 2) Recorridos -------------------------------------------------------
    std::cout << "2) Recorridos\n";
    arbol.mostrarPreOrden("   pre-orden   (raiz, izq, der): ");
    arbol.mostrarInOrden("   in-orden    (izq, raiz, der): ");
    arbol.mostrarPostOrden("   post-orden  (izq, der, raiz): ");
    arbol.porNiveles("   por niveles (BFS):           ");
    std::cout << "\n";

    // --- 3) Medidas y formas -------------------------------------------------
    std::cout << "3) Medidas y formas\n";
    std::cout << "   altura = " << arbol.altura()
              << "   nodos = " << arbol.contarNodos()
              << "   hojas = " << arbol.contarHojas()
              << "   con un solo hijo = " << arbol.contarConUnHijo() << "\n";
    std::cout << "   esLleno = " << std::boolalpha << arbol.esLleno()
              << "   esCompleto = " << arbol.esCompleto()
              << "   esPerfecto = " << arbol.esPerfecto()
              << "   esBalanceado = " << arbol.esBalanceado() << "\n\n";

    // --- 4) Insertar un nodo mas: deja de ser perfecto ----------------------
    std::cout << "4) Insertar 8 por niveles (se cuelga de 4)\n";
    arbol.insertarPorNiveles(8);
    arbol.porNiveles("   por niveles: ");
    std::cout << "   esLleno = " << arbol.esLleno()
              << "   esCompleto = " << arbol.esCompleto()
              << "   esPerfecto = " << arbol.esPerfecto() << "\n\n";

    // --- 5) Espejo -----------------------------------------------------------
    std::cout << "5) Espejo (intercambia izquierda y derecha)\n";
    arbol.mostrarPreOrden("   antes:   ");
    arbol.espejo();
    arbol.mostrarPreOrden("   espejo:  ");
    arbol.espejo();
    arbol.mostrarPreOrden("   otra vez: ");
    std::cout << "\n";

    // --- 6) Copia profunda ---------------------------------------------------
    std::cout << "6) Copia profunda\n";
    ArbolBinario<int> copia = arbol;
    copia.insertarHijo(8, 99, true);
    std::cout << "   igualA tras modificar la copia = "
              << std::boolalpha << arbol.igualA(copia) << "\n";
    std::cout << "   original sigue con " << arbol.contarNodos()
              << " nodos; la copia con " << copia.contarNodos() << "\n\n";

    // --- 7) Buscar, minimo, maximo ------------------------------------------
    std::cout << "7) Consultas\n";
    std::cout << "   buscar(6) = " << arbol.buscar(6)
              << "   buscar(99) = " << arbol.buscar(99)
              << "   contiene(3) = " << arbol.contiene(3) << "\n";
    std::cout << "   minimo = " << arbol.minimo()
              << "   maximo = " << arbol.maximo() << "\n\n";

    // --- 8) Camino y ancestro comun -----------------------------------------
    std::cout << "8) Camino y ancestro comun mas bajo\n";
    int camino[32];
    int largo = 0;
    if (arbol.caminoHasta(8, camino, largo)) {
        std::cout << "   camino hasta 8: ";
        for (int i = 0; i < largo; i++) std::cout << camino[i] << " ";
        std::cout << "\n";
    }
    std::cout << "   LCA(4, 5) = " << arbol.ancestroComunMasBajo(4, 5) << "\n";
    std::cout << "   LCA(4, 6) = " << arbol.ancestroComunMasBajo(4, 6) << "\n\n";

    // --- 9) Diametro ---------------------------------------------------------
    std::cout << "9) Diametro (aristas del camino mas largo entre dos hojas)\n";
    std::cout << "   diametro = " << arbol.diametro() << "\n\n";

    // --- 10) Arbol torcido: lleno/balanceado --------------------------------
    std::cout << "10) Arbol torcido a la izquierda\n";
    ArbolBinario<int> torcido;
    torcido.insertarPorNiveles(10);
    torcido.insertarHijo(10, 20, true);
    torcido.insertarHijo(20, 30, true);
    torcido.insertarHijo(30, 40, true);
    torcido.mostrarAcostado();
    std::cout << "   altura = " << torcido.altura()
              << "   esLleno = " << std::boolalpha << torcido.esLleno()
              << "   esCompleto = " << torcido.esCompleto()
              << "   esBalanceado = " << torcido.esBalanceado()
              << "   diametro = " << torcido.diametro() << "\n\n";

    // --- 11) Casos limite ----------------------------------------------------
    std::cout << "11) Casos limite\n";
    ArbolBinario<int> vacio;
    std::cout << "   vacio: estaVacia = " << vacio.estaVacia()
              << "  altura = " << vacio.altura()
              << "  hojas = " << vacio.contarHojas()
              << "  minimo = " << vacio.minimo() << "\n";
    std::cout << "   esLleno = " << vacio.esLleno()
              << "  esCompleto = " << vacio.esCompleto()
              << "  esPerfecto = " << vacio.esPerfecto()
              << "  esBalanceado = " << vacio.esBalanceado() << "\n";
    std::cout << "   insertarHijo en vacio = " << vacio.insertarHijo(1, 2, true)
              << "  (no existe el padre)\n";
    vacio.limpiar();

    ArbolBinario<int> unico;
    unico.insertarPorNiveles(42);
    std::cout << "   un solo nodo: altura = " << unico.altura()
              << "  hojas = " << unico.contarHojas()
              << "  esPerfecto = " << unico.esPerfecto()
              << "  diametro = " << unico.diametro() << "\n";

    std::cout << "\nFin de la plantilla.\n";
    return 0;
}
