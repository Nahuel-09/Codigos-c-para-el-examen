#include <iostream>
#include <vector>
using namespace std;

enum Prioridad {
    BAJA = 3,
    MEDIA = 2,
    ALTA = 1
};

class Ticket {
private:
    int id;
    string descripcion;
    Prioridad prioridad;

public:
    Ticket(int id, const string& desc, Prioridad p) : id(id), descripcion(desc), prioridad(p) {}

    inline int getId() const { return id; }
    inline Prioridad getPrioridad() const { return prioridad; }

    void mostrarInfo() const {
        cout << "ID: " << id << "\n";
        cout << "Descripcion: " << descripcion << "\n";
        cout << "Prioridad: ";
        if (prioridad == ALTA) cout << "ALTA";
        else if (prioridad == MEDIA) cout << "MEDIA";
        else cout << "BAJA";
        cout << "\n";
    }
};

class SistemaSoporte {
private:
    vector<Ticket> tickets;
    int contadorID;

public:
    SistemaSoporte() : contadorID(1) {}

    void agregarTicket() {
        string desc;
        int p;

        cout << "Ingrese la descripcion del ticket: ";
        cin.ignore();
        getline(cin, desc);

        cout << "Ingrese prioridad (1 = ALTA, 2 = MEDIA, 3 = BAJA): ";
        cin >> p;

        Ticket nuevo(contadorID, desc, static_cast<Prioridad>(p));
        tickets.push_back(nuevo);
        contadorID++;

        cout << "Ticket agregado correctamente.\n";
    }

    void atenderSiguienteTicket() {
        if (tickets.empty()) {
            cout << "No hay tickets para atender.\n";
            return;
        }

        int indicePrioritario = 0;
        for (int i = 1; i < tickets.size(); ++i) {
            if (tickets[i].getPrioridad() < tickets[indicePrioritario].getPrioridad()) {
                indicePrioritario = i;
            }
        }

        cout << "Atendiendo el siguiente ticket: \n";
        tickets[indicePrioritario].mostrarInfo();
        tickets.erase(tickets.begin() + indicePrioritario);
    }

    void verSiguienteTicket() {
        if (tickets.empty()) {
            cout << "No hay tickets para mostrar.\n";
            return;
        }

        int indicePrioritario = 0;
        for (int i = 1; i < tickets.size(); ++i) {
            if (tickets[i].getPrioridad() < tickets[indicePrioritario].getPrioridad()) {
                indicePrioritario = i;
            }
        }

        cout << "Siguiente ticket a ser atendido:\n";
        tickets[indicePrioritario].mostrarInfo();
    }
};

int main() {
    SistemaSoporte sistema;
    int opcion;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Agregar ticket\n";
        cout << "2. Ver siguiente ticket\n";
        cout << "3. Atender siguiente ticket\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: sistema.agregarTicket(); break;
            case 2: sistema.verSiguienteTicket(); break;
            case 3: sistema.atenderSiguienteTicket(); break;
            case 4: cout << "Saliendo del sistema.\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 4);

    return 0;
}