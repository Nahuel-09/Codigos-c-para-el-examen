#include <iostream>
using namespace std;

struct Nodo {
    int dato;
    Nodo* izquierdo;
    Nodo* derecho;

    Nodo(int valor) : dato(valor), izquierdo(nullptr), derecho(nullptr) {}
};

class BST {
private:
    Nodo* raiz;

    Nodo* insertar(Nodo* nodo, int valor) {
        if (!nodo) return new Nodo(valor);
        if (valor < nodo->dato)
            nodo->izquierdo = insertar(nodo->izquierdo, valor);
        else if (valor > nodo->dato)
            nodo->derecho = insertar(nodo->derecho, valor);
        return nodo;
    }

    Nodo* buscar(Nodo* nodo, int valor) {
        if (!nodo || nodo->dato == valor) return nodo;
        if (valor < nodo->dato)
            return buscar(nodo->izquierdo, valor);
        return buscar(nodo->derecho, valor);
    }

    Nodo* encontrarMinimo(Nodo* nodo) {
        while (nodo && nodo->izquierdo)
            nodo = nodo->izquierdo;
        return nodo;
    }

    Nodo* eliminar(Nodo* nodo, int valor) {
        if (!nodo) return nullptr;

        if (valor < nodo->dato)
            nodo->izquierdo = eliminar(nodo->izquierdo, valor);
        else if (valor > nodo->dato)
            nodo->derecho = eliminar(nodo->derecho, valor);
        else {
            // Nodo con un hijo o sin hijos
            if (!nodo->izquierdo) {
                Nodo* temp = nodo->derecho;
                delete nodo;
                return temp;
            } else if (!nodo->derecho) {
                Nodo* temp = nodo->izquierdo;
                delete nodo;
                return temp;
            }
            // Nodo con dos hijos
            Nodo* temp = encontrarMinimo(nodo->derecho);
            nodo->dato = temp->dato;
            nodo->derecho = eliminar(nodo->derecho, temp->dato);
        }
        return nodo;
    }

    void inorden(Nodo* nodo) {
        if (!nodo) return;
        inorden(nodo->izquierdo);
        cout << nodo->dato << " ";
        inorden(nodo->derecho);
    }

    void preorden(Nodo* nodo) {
        if (!nodo) return;
        cout << nodo->dato << " ";
        preorden(nodo->izquierdo);
        preorden(nodo->derecho);
    }

    void postorden(Nodo* nodo) {
        if (!nodo) return;
        postorden(nodo->izquierdo);
        postorden(nodo->derecho);
        cout << nodo->dato << " ";
    }

public:
    BST() : raiz(nullptr) {}

    void insertar(int valor) {
        raiz = insertar(raiz, valor);
    }

    void eliminar(int valor) {
        raiz = eliminar(raiz, valor);
    }

    bool buscar(int valor) {
        return buscar(raiz, valor) != nullptr;
    }

    void imprimirInorden() {
        cout << "Inorden: ";
        inorden(raiz);
        cout << endl;
    }

    void imprimirPreorden() {
        cout << "Preorden: ";
        preorden(raiz);
        cout << endl;
    }

    void imprimirPostorden() {
        cout << "Postorden: ";
        postorden(raiz);
        cout << endl;
    }
};

// === MAIN ===
int main() {
    BST arbol;
    int opcion, valor;

    do {
        cout << "\n--- MENU BST ---\n";
        cout << "1. Insertar\n";
        cout << "2. Eliminar\n";
        cout << "3. Buscar\n";
        cout << "4. Mostrar Inorden\n";
        cout << "5. Mostrar Preorden\n";
        cout << "6. Mostrar Postorden\n";
        cout << "0. Salir\n";
        cout << "Elige una opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Valor a insertar: ";
                cin >> valor;
                arbol.insertar(valor);
                break;
            case 2:
                cout << "Valor a eliminar: ";
                cin >> valor;
                arbol.eliminar(valor);
                break;
            case 3:
                cout << "Valor a buscar: ";
                cin >> valor;
                if (arbol.buscar(valor))
                    cout << "Elemento encontrado.\n";
                else
                    cout << "Elemento no encontrado.\n";
                break;
            case 4:
                arbol.imprimirInorden();
                break;
            case 5:
                arbol.imprimirPreorden();
                break;
            case 6:
                arbol.imprimirPostorden();
                break;
            case 0:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opción inválida.\n";
        }
    } while (opcion != 0);

    return 0;
}
