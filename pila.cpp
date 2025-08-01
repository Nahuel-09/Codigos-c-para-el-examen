#include <iostream>
using namespace std;

struct Ticket {
    int id;
    string descripcion;
    int prioridad; // 3 = Alta, 2 = Media, 1 = Baja
    Ticket* siguiente;

    Ticket(int id, string desc, int prioridad) {
        this->id = id;
        this->descripcion = desc;
        this->prioridad = prioridad;
        this->siguiente = nullptr;
    }

    void mostrar() {
        cout << "Ticket ID: " << id << ", Prioridad: ";
        if (prioridad == 3) cout << "Alta";
        else if (prioridad == 2) cout << "Media";
        else cout << "Baja";
        cout << ", Descripcion: " << descripcion << endl;
    }
};

class SistemaSoporte {
private:
    Ticket* cabeza;

public:
    SistemaSoporte() {
        cabeza = nullptr;
    }

    bool estaVacio() {
        return cabeza == nullptr;
    }

    void agregarTicket(int id, string desc, int prioridad) {
        Ticket* nuevo = new Ticket(id, desc, prioridad);
        if (estaVacio() || prioridad > cabeza->prioridad) {
            nuevo->siguiente = cabeza;
            cabeza = nuevo;
        } else {
            Ticket* actual = cabeza;
            while (actual->siguiente != nullptr && actual->siguiente->prioridad >= prioridad) {
                actual = actual->siguiente;
            }
            nuevo->siguiente = actual->siguiente;
            actual->siguiente = nuevo;
        }
        cout << "Ticket agregado correctamente.\n";
    }

    void verSiguienteTicket() {
        if (estaVacio()) {
            cout << "No hay tickets pendientes.\n";
            return;
        }
        cout << "Siguiente ticket a atender:\n";
        cabeza->mostrar();
    }

    void atenderSiguienteTicket() {
        if (estaVacio()) {
            cout << "No hay tickets para atender.\n";
            return;
        }
        Ticket* atendido = cabeza;
        cabeza = cabeza->siguiente;
        cout << "Atendiendo ticket:\n";
        atendido->mostrar();
        delete atendido;
    }

    ~SistemaSoporte() {
        while (!estaVacio()) {
            atenderSiguienteTicket();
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
                soporte.agregarTicket(contadorId++, desc, prioridad);
                break;
            }
            case 2:
                soporte.verSiguienteTicket();
                break;
            case 3:
                soporte.atenderSiguienteTicket();
                break;
            case 4:
                cout << "Saliendo del sistema.\n";
                break;
            default:
                cout << "Opción no válida.\n";
        }

    } while (opcion != 5);

    return 0;
}
