#include <iostream>
using namespace std;

struct Nodo {
    Ticket ticket;
    Nodo* next;
    Nodo(Ticket t) : ticket(t), next(nullptr) {}
};

class Ticket {
private:
    int id;
    string descripcion;
    int prioridad; // 1 = Alta, 2 = Media, 3 = Baja

public:
    Ticket(int id, string desc, int prio) : id(id), descripcion(desc), prioridad(prio) {}

    int getPrioridad() const { return prioridad; }

    void mostrar() const {
        cout << "Ticket ID: " << id
             << ", Descripción: " << descripcion
             << ", Prioridad: " << (prioridad == 1 ? "Alta" : prioridad == 2 ? "Media" : "Baja")
             << endl;
    }
};

class SistemaSoporte {
private:
    Nodo* inicio;

public:
    SistemaSoporte() : inicio(nullptr) {}

    ~SistemaSoporte() {
        while (inicio != nullptr) {
            Nodo* temp = inicio;
            inicio = inicio->next;
            delete temp;
        }
    }

    bool estaVacio() const {
        return inicio == nullptr;
    }

    void agregarTicket(Ticket t) {
        Nodo* nuevo = new Nodo(t);
        if (estaVacio() || t.getPrioridad() < inicio->ticket.getPrioridad()) {
            nuevo->next = inicio;
            inicio = nuevo;
        } else {
            Nodo* actual = inicio;
            while (actual->next != nullptr && actual->next->ticket.getPrioridad() <= t.getPrioridad()) {
                actual = actual->next;
            }
            nuevo->next = actual->next;
            actual->next = nuevo;
        }
        cout << "Ticket agregado con éxito.\n";
    }

    void atenderSiguienteTicket() {
        if (estaVacio()) {
            cout << "No hay tickets pendientes.\n";
            return;
        }
        cout << "\nAtendiendo ticket:\n";
        inicio->ticket.mostrar();
        Nodo* temp = inicio;
        inicio = inicio->next;
        delete temp;
    }

    void verSiguienteTicket() const {
        if (estaVacio()) {
            cout << "No hay tickets pendientes.\n";
            return;
        }
        cout << "\nPróximo ticket a atender:\n";
        inicio->ticket.mostrar();
    }

    void mostrarTodosLosTickets() const {
        if (estaVacio()) {
            cout << "No hay tickets en el sistema.\n";
            return;
        }

        cout << "\nLista de todos los tickets pendientes:\n";
        Nodo* actual = inicio;
        while (actual != nullptr) {
            actual->ticket.mostrar();
            actual = actual->next;
        }
    }
};

int main() {
    SistemaSoporte soporte;
    int opcion;
    int contadorId = 1;

    do {
        cout << "\n--- Sistema de Tickets de Soporte ---\n";
        cout << "1. Agregar nuevo ticket\n";
        cout << "2. Ver siguiente ticket\n";
        cout << "3. Atender siguiente ticket\n";
        cout << "4. Mostrar todos los tickets\n";
        cout << "5. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        cin.ignore(); // Limpia el buffer del Enter
        switch (opcion) {
            case 1: {
                string desc;
                int prioridad;
                cout << "Ingrese descripción del ticket: ";
                getline(cin, desc);
                cout << "Ingrese prioridad (1 = Alta, 2 = Media, 3 = Baja): ";
                cin >> prioridad;
                soporte.agregarTicket(Ticket(contadorId++, desc, prioridad));
                break;
            }
            case 2:
                soporte.verSiguienteTicket();
                break;
            case 3:
                soporte.atenderSiguienteTicket();
                break;
            case 4:
                soporte.mostrarTodosLosTickets();
                break;
            case 5:
                cout << "Saliendo del sistema.\n";
                break;
            default:
                cout << "Opción no válida.\n";
        }

    } while (opcion != 5);

    return 0;
}
