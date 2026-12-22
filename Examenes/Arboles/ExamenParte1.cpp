/*1. crear u arbol binario donde los valores se acomoden de tal manera que todos los nodos e un nivel superior 
(la raiz es el nodo mas grande)
sean mayores a todos aquellos en un nivel inferior. 
ajustar el arbol cuando se elimine o se agregue un valor para no perder el orden

Se representa con un arreglo en orden por niveles (como un heap):
       nivel 0: indice 0
       nivel 1: indices 1..2
       nivel 2: indices 3..6
       nivel 3: indices 7..14
       ...

Para que se cumpla la propiedad el arregllo se mantiene ordenado de mayor a menor
al insertar se busca su posicion, al eliminar se corre el resto. 
*/

#include <iostream>
using namespace std;

const int MAXIMO = 100;

class ArbolNiveles {
private:
    int datos[MAXIMO];
    int cantidad;

public:
    ArbolNiveles() : cantidad(0) {}

    bool estaVacio() const { return cantidad == 0; }
    int tamano() const { return cantidad; }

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

    // Devuelve false si el valor no existe
    bool eliminar(int valor) {
        int posicion = -1;
        for (int i = 0; i < cantidad; i++) {
            if (datos[i] == valor) {
                posicion = i;
                break;
            }
        }

        if (posicion == -1) return false;

        for (int i = posicion; i < cantidad - 1; i++) {
            datos[i] = datos[i + 1];
        }
        cantidad--;
        return true;
    }

    int maximo() const {
        return estaVacio() ? -1 : datos[0];
    }

    // Muestra valores agrupados por nivel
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

    // Muestra el arbol acostado: derecha arriba, izquierda abajo.
    void mostrarArbol() const {
        if (estaVacio()) {
            cout << "  (arbol vacio)\n";
            return;
        }
        mostrarRama(0, 0);
    }

private:
    void mostrarRama(int indice, int nivel) const {
        if (indice >= cantidad) return;

        mostrarRama(2 * indice + 2, nivel + 1);   // hijo derecho
        for (int i = 0; i < nivel; i++) cout << "    ";
        cout << datos[indice] << "\n";
        mostrarRama(2 * indice + 1, nivel + 1);   // hijo izquierdo
    }
};

int main() {
    ArbolNiveles arbol;
    int opcion = -1;

    while (opcion != 0) {
        cout << "\nARBOL POR NIVELES\n";
        cout << "1. Insertar\n";
        cout << "2. Eliminar\n";
        cout << "3. Mostrar niveles\n";
        cout << "4. Mostrar arbol\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";

        if (!(cin >> opcion)) break;
        if (opcion == 1) {
            int valor;
            cout << "Valor a insertar: ";
            cin >> valor;
            if (arbol.insertar(valor)) {
                cout << "Insertado.\n";
            } else {
                cout << "El arbol esta lleno.\n";
            }
            arbol.mostrarNiveles();
        } else if (opcion == 2) {
            int valor;
            cout << "Valor a eliminar: ";
            cin >> valor;
            if (arbol.eliminar(valor)) {
                cout << "Eliminado.\n";
            } else {
                cout << "Ese valor no existe.";
            }
            arbol.mostrarNiveles();
        } else if (opcion == 3) {
            arbol.mostrarNiveles();
        } else if (opcion == 4) {
            arbol.mostrarArbol();
        } else if (opcion == 0) {
            cout << "Fin.\n";
        } else {
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}
