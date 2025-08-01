#include <iostream>
#include <stdexcept>
#include <limits>
using namespace std;

struct Ticket {
    int id;
    string descripcion;
    int prioridad;

    Ticket(int id, string descripcion, int prioridad)
        : id(id), descripcion(descripcion), prioridad(prioridad) {}

    void mostrar() const {
        cout << "ID: " << id << ", Prioridad: " << prioridad << ", Descripción: " << descripcion << endl;
    }
};

struct Nodo {
    Nodo* anterior;
    Ticket data;
    Nodo* siguiente;
    Nodo(Ticket data, Nodo* anterior = nullptr, Nodo* siguiente = nullptr)
        : anterior(anterior), data(data), siguiente(siguiente) {}
};

class SistemaSoporte {
    Nodo* principio;

public:
    SistemaSoporte() : principio(nullptr) {}

    void agregarTicket(int id, const string& descripcion, int prioridad) {
        Ticket nuevo(id, descripcion, prioridad);
        Nodo* nuevoNodo = new Nodo(nuevo);

        if (!principio) {
            principio = nuevoNodo;
            return;
        }

        Nodo* actual = principio;
        Nodo* anterior = nullptr;

        while (actual && actual->data.prioridad <= prioridad) {
            anterior = actual;
            actual = actual->siguiente;
        }

        if (!anterior) {
            nuevoNodo->siguiente = principio;
            principio->anterior = nuevoNodo;
            principio = nuevoNodo;
        } else {
            nuevoNodo->siguiente = actual;
            nuevoNodo->anterior = anterior;
            anterior->siguiente = nuevoNodo;
            if (actual) actual->anterior = nuevoNodo;
        }
    }

    void atenderSiguienteTicket() {
        if (!principio) {
            cout << "No hay tickets pendientes." << endl;
            return;
        }

        Nodo* aEliminar = principio;
        cout << "Atendiendo ticket: ";
        aEliminar->data.mostrar();

        principio = principio->siguiente;
        if (principio) principio->anterior = nullptr;
        delete aEliminar;
    }

    void verSiguienteTicket() const {
        if (!principio) {
            cout << "No hay tickets pendientes." << endl;
        } else {
            cout << "Siguiente ticket a atender: ";
            principio->data.mostrar();
        }
    }

    bool estaVacio() const {
        return principio == nullptr;
    }

    ~SistemaSoporte() {
        while (principio) {
            Nodo* temp = principio;
            principio = principio->siguiente;
            delete temp;
        }
    }
};

void limpiarEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    SistemaSoporte sistema;
    int opcion;
    int siguienteId = 1;

    do {
        cout << "\n=== Sistema de Soporte ===\n";
        cout << "1. Agregar ticket\n";
        cout << "2. Ver siguiente ticket a atender\n";
        cout << "3. Atender siguiente ticket\n";
        cout << "4. Salir\n";
        cout << "Ingrese una opción: ";
        cin >> opcion;

        if(cin.fail()) {
            cout << "Entrada inválida. Intente nuevamente.\n";
            limpiarEntrada();
            continue;
        }

        switch (opcion) {
            case 1: {
                limpiarEntrada();
                string descripcion;
                int prioridad;

                cout << "Ingrese descripción del ticket: ";
                getline(cin, descripcion);
                cout << "Ingrese prioridad (1=Alta, 2=Media, 3=Baja): ";
                cin >> prioridad;

                if (prioridad < 1 || prioridad > 3) {
                    cout << "Prioridad inválida. Debe ser 1, 2 o 3.\n";
                    break;
                }

                sistema.agregarTicket(siguienteId++, descripcion, prioridad);
                cout << "Ticket agregado correctamente.\n";
                break;
            }
            case 2:
                sistema.verSiguienteTicket();
                break;
            case 3:
                sistema.atenderSiguienteTicket();
                break;
            case 4:
                cout << "Saliendo del sistema.\n";
                break;
            default:
                cout << "Opción inválida, intente de nuevo.\n";
        }
    } while (opcion != 4);

    return 0;
}
