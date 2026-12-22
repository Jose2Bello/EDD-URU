
#include <iostream>
using namespace std;

struct Nodo {
    int valor;
    Nodo* izq;
    Nodo* der;
    int altura;

    Nodo(int v) : valor(v), izq(nullptr), der(nullptr), altura(1) {}
};

int mayor(int a, int b) { return a > b ? a : b; }

int altura(Nodo* n) { return n ? n->altura : 0; }

int factor(Nodo* n) { return n ? altura(n->izq) - altura(n->der) : 0; }

void actualizarAltura(Nodo* n) {
    if (n) n->altura = 1 + mayor(altura(n->izq), altura(n->der));
}


void imprimirFactor(const char* paso, Nodo* n) {
    if (!n) return;

    int izq = altura(n->izq);
    int der = altura(n->der);
    int fe = factor(n);

    cout << "" << paso << "nodo " << n->valor
         << ": FE = " << izq << " - " << der << " = ";
    if (fe > 0) cout << "+";
    cout << fe << "\n";
}

Nodo* insertar(Nodo* r, int v) {
    if (!r) {
        Nodo* nuevo = new Nodo(v);
        imprimirFactor("insertar", nuevo); 
        return nuevo;
    }

    if (v < r->valor)      r->izq = insertar(r->izq, v);
    else if (v > r->valor) r->der = insertar(r->der, v);
    else                   return r;         
    actualizarAltura(r);
    imprimirFactor("insertar", r);            
    return r;
}

Nodo* minimo(Nodo* n) {
    while (n && n->izq) n = n->izq;
    return n;
}

Nodo* eliminar(Nodo* r, int v) {
    if (!r) return r;

    if (v < r->valor) {
        r->izq = eliminar(r->izq, v);
    } else if (v > r->valor) {
        r->der = eliminar(r->der, v);
    } else if (!r->izq) {
        Nodo* t = r; r = r->der; delete t;
    } else if (!r->der) {
        Nodo* t = r; r = r->izq; delete t;
    } else {
        Nodo* s = minimo(r->der);
        r->valor = s->valor;
        r->der = eliminar(r->der, s->valor);
    }

    if (!r) return r;

    actualizarAltura(r);
    imprimirFactor("eliminar", r);            
    return r;
}

int main() {
    Nodo* raiz = nullptr;

    cout << "FE(nodo) = altura(izq) - altura(der)\n";

    int datos[] = {20, 10, 30, 5, 3};
    for (int v : datos) {
        cout << "\nInsertar " << v << ":\n";
        raiz = insertar(raiz, v);
    }

    int borrar[] = {5, 30};
    for (int v : borrar) {
        cout << "\nEliminar " << v << ":\n";
        raiz = eliminar(raiz, v);
    }

    return 0;
}
