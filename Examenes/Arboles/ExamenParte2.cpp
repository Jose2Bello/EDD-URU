/*2. Con el arbol del ejercicio anterior, calcular la rama desde la raiz con el menos valor de la suma 
de sus nodos,
y a partir de dichos nodos crear u arbol binario normal balanceado
*/

#include <iostream>
using namespace std;

const int MAXIMO = 100;


// Arbol de la parte 1
class ArbolNiveles {
private:
    int datos[MAXIMO];
    int cantidad;

    void buscarRamaMinima(int indice, int sumaActual,
                          int actual[], int largoActual,
                          int mejor[], int& mejorLargo,
                          int& mejorSuma) const {
        sumaActual += datos[indice];
        actual[largoActual] = datos[indice];
        largoActual++;

        int izq = 2 * indice + 1;
        int der = 2 * indice + 2;
        bool tieneIzq = izq < cantidad;
        bool tieneDer = der < cantidad;

        if (!tieneIzq && !tieneDer) {
            if (mejorLargo == 0 || sumaActual < mejorSuma) {
                mejorSuma = sumaActual;
                mejorLargo = largoActual;
                for (int i = 0; i < largoActual; i++) {
                    mejor[i] = actual[i];
                }
            }
            return;
        }

        if (tieneIzq) {
            buscarRamaMinima(izq, sumaActual, actual, largoActual,
                             mejor, mejorLargo, mejorSuma);
        }
        if (tieneDer) {
            buscarRamaMinima(der, sumaActual, actual, largoActual,
                             mejor, mejorLargo, mejorSuma);
        }
    }

public:
    ArbolNiveles() : cantidad(0) {}

    bool insertar(int valor) {
        if (cantidad >= MAXIMO) return false;

        datos[cantidad] = valor;
        int i = cantidad;
        cantidad++;

        while (i > 0 && datos[i] > datos[i - 1]) {
            int auxiliar = datos[i];
            datos[i] = datos[i - 1];
            datos[i - 1] = auxiliar;
            i--;
        }
        return true;
    }

    bool estaVacio() const { return cantidad == 0; }
    int tamano() const { return cantidad; }

    void mostrarNiveles() const {
        if (estaVacio()) {
            cout << "  (arbol vacio)\n";
            return;
        }

        int nivel = 0;
        int inicio = 0;
        int fin = 0;

        while (inicio < cantidad) {
            cout << "  Nivel " << nivel << ": ";
            for (int i = inicio; i <= fin && i < cantidad; i++) {
                cout << datos[i] << " ";
            }
            cout << "\n";

            nivel++;
            inicio = fin + 1;
            fin = 2 * fin + 2;
        }
    }

    // Devuelve la rama raiz->hoja de menor suma.
    bool ramaMinima(int camino[], int& largo, int& suma) const {
        if (estaVacio()) return false;

        int actual[MAXIMO];
        int mejor[MAXIMO];
        int mejorLargo = 0;
        int mejorSuma = 0;

        buscarRamaMinima(0, 0, actual, 0, mejor, mejorLargo, mejorSuma);

        for (int i = 0; i < mejorLargo; i++) camino[i] = mejor[i];
        largo = mejorLargo;
        suma = mejorSuma;
        return true;
    }
};

// Arbol binario balanceado

struct NodoBalanceado {
    int valor;
    NodoBalanceado* izq;
    NodoBalanceado* der;

    NodoBalanceado(int v) : valor(v), izq(nullptr), der(nullptr) {}
};

void ordenarAscendente(int valores[], int cantidad) {
    for (int i = 1; i < cantidad; i++) {
        int clave = valores[i];
        int j = i - 1;
        while (j >= 0 && valores[j] > clave) {
            valores[j + 1] = valores[j];
            j--;
        }
        valores[j + 1] = clave;
    }
}

NodoBalanceado* construirBalanceado(int valores[], int inicio, int fin) {
    if (inicio > fin) return nullptr;

    int medio = (inicio + fin) / 2;
    NodoBalanceado* raiz = new NodoBalanceado(valores[medio]);

    raiz->izq = construirBalanceado(valores, inicio, medio - 1);
    raiz->der = construirBalanceado(valores, medio + 1, fin);
    return raiz;
}

void mostrarBalanceado(NodoBalanceado* nodo, int nivel) {
    if (nodo == nullptr) return;

    mostrarBalanceado(nodo->der, nivel + 1);
    for (int i = 0; i < nivel; i++) cout << "    ";
    cout << nodo->valor << "\n";
    mostrarBalanceado(nodo->izq, nivel + 1);
}

void inOrden(NodoBalanceado* nodo) {
    if (nodo == nullptr) return;
    inOrden(nodo->izq);
    cout << nodo->valor << " ";
    inOrden(nodo->der);
}

void liberar(NodoBalanceado* nodo) {
    if (nodo == nullptr) return;
    liberar(nodo->izq);
    liberar(nodo->der);
    delete nodo;
}


int main() {
    ArbolNiveles arbol;
    int cantidad = 0;

    cout << "Cantidad de valores del arbol de la parte 1: ";
    cin >> cantidad;

    if (cantidad <= 0) {
        cout << "No hay valores para procesar.\n";
        return 0;
    }

    cout << "Ingrese los " << cantidad << " valores:\n";
    for (int i = 0; i < cantidad; i++) {
        int valor;
        cin >> valor;
        if (!arbol.insertar(valor)) {
            cout << "El arbol esta lleno.\n";
            break;
        }
    }

    cout << "\nArbol original:\n";
    arbol.mostrarNiveles();

    int camino[MAXIMO];
    int largo = 0;
    int suma = 0;

    if (!arbol.ramaMinima(camino, largo, suma)) {
        cout << "El arbol esta vacio.\n";
        return 0;
    }

    cout << "\nRama de menor suma (raiz -> hoja):\n  ";
    for (int i = 0; i < largo; i++) {
        cout << camino[i];
        if (i + 1 < largo) cout << " -> ";
    }
    cout << "\n  Suma = " << suma << "\n";

    int valores[MAXIMO];
    for (int i = 0; i < largo; i++) valores[i] = camino[i];
    ordenarAscendente(valores, largo);

    NodoBalanceado* balanceado =
        construirBalanceado(valores, 0, largo - 1);

    cout << "\nArbol binario balanceado con los nodos de esa rama:\n";
    mostrarBalanceado(balanceado, 0);
    cout << "  In-orden: ";
    inOrden(balanceado);
    cout << "\n";

    liberar(balanceado);
    return 0;
}
