#include <iostream>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

struct Empleado {
    int codigo;
    string nombre;
    string cargo;
};

struct Nodo {
    Empleado dato;
    Nodo* izquierdo;
    Nodo* derecho;
    Nodo(Empleado emp) : dato(emp), izquierdo(nullptr), derecho(nullptr) {}
};

class ArbolBST {
private:
    Nodo* raiz;

    Nodo* insertar(Nodo* nodo, Empleado emp) {
        if (nodo == nullptr) return new Nodo(emp);
        if (emp.codigo < nodo->dato.codigo)
            nodo->izquierdo = insertar(nodo->izquierdo, emp);
        else if (emp.codigo > nodo->dato.codigo)
            nodo->derecho = insertar(nodo->derecho, emp);
        else
            cout << "\n[!] El codigo " << emp.codigo << " ya existe.\n";
        return nodo;
    }

    Nodo* buscar(Nodo* nodo, int codigo) {
        if (nodo == nullptr || nodo->dato.codigo == codigo) return nodo;
        if (codigo < nodo->dato.codigo) return buscar(nodo->izquierdo, codigo);
        return buscar(nodo->derecho, codigo);
    }

    void inorden(Nodo* nodo) {
        if (nodo == nullptr) return;
        inorden(nodo->izquierdo);
        mostrarEmpleado(nodo);
        inorden(nodo->derecho);
    }

    void preorden(Nodo* nodo) {
        if (nodo == nullptr) return;
        mostrarEmpleado(nodo);
        preorden(nodo->izquierdo);
        preorden(nodo->derecho);
    }

    void postorden(Nodo* nodo) {
        if (nodo == nullptr) return;
        postorden(nodo->izquierdo);
        postorden(nodo->derecho);
        mostrarEmpleado(nodo);
    }

    int altura(Nodo* nodo) {
        if (nodo == nullptr) return 0;
        return 1 + max(altura(nodo->izquierdo), altura(nodo->derecho));
    }

    void mostrarHojas(Nodo* nodo) {
        if (nodo == nullptr) return;
        if (nodo->izquierdo == nullptr && nodo->derecho == nullptr) {
            mostrarEmpleado(nodo);
        }
        mostrarHojas(nodo->izquierdo);
        mostrarHojas(nodo->derecho);
    }

    void mostrarEmpleado(Nodo* nodo) {
        cout << "Codigo: " << nodo->dato.codigo
             << " | Nombre: " << nodo->dato.nombre
             << " | Cargo: " << nodo->dato.cargo << endl;
    }

public:
    ArbolBST() : raiz(nullptr) {}

    void insertarEmpleado(Empleado emp) { raiz = insertar(raiz, emp); }

    void buscarEmpleado(int codigo) {
        Nodo* res = buscar(raiz, codigo);
        if (res) { cout << "\nEmpleado encontrado:\n"; mostrarEmpleado(res); }
        else cout << "\nEmpleado no encontrado.\n";
    }

    void mostrarRaiz() {
        if (raiz) { cout << "\nRaiz del arbol:\n"; mostrarEmpleado(raiz); }
        else cout << "\nEl arbol esta vacio.\n";
    }

    void mostrarInorden() { cout << "\nRecorrido Inorden:\n"; inorden(raiz); }
    void mostrarPreorden() { cout << "\nRecorrido Preorden:\n"; preorden(raiz); }
    void mostrarPostorden() { cout << "\nRecorrido Postorden:\n"; postorden(raiz); }
    void mostrarAltura() { cout << "\nAltura del arbol: " << altura(raiz) << endl; }
    void mostrarNodosHoja() { cout << "\nNodos hoja:\n"; mostrarHojas(raiz); }
};

// Limpia el buffer para evitar saltos de linea y bucles
void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    ArbolBST arbol;
    int opcion;

    do {
        cout << "\n===== MENU ARBOL BST EMPRESARIAL =====\n";
        cout << "1. Insertar empleado\n";
        cout << "2. Buscar empleado\n";
        cout << "3. Mostrar raiz\n";
        cout << "4. Recorrido inorden\n";
        cout << "5. Recorrido preorden\n";
        cout << "6. Recorrido postorden\n";
        cout << "7. Mostrar altura\n";
        cout << "8. Mostrar hojas\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        
        if (!(cin >> opcion)) {
            limpiarBuffer();
            continue;
        }

        switch (opcion) {
            case 1: {
                Empleado emp;
                int t;
                cout << "Codigo: "; cin >> emp.codigo;
                limpiarBuffer();
                cout << "Nombre: "; getline(cin, emp.nombre);
                cout << "Elija el cargo:\n1. Raiz\n2. Nodo interno\n3. Hoja\nOpcion: ";
                cin >> t;
                if(t == 1) emp.cargo = "Raiz";
                else if(t == 2) emp.cargo = "Nodo interno";
                else emp.cargo = "Hoja";
                arbol.insertarEmpleado(emp);
                break;
            }
            case 2: {
                int c; cout << "Ingrese codigo a buscar: "; cin >> c;
                arbol.buscarEmpleado(c);
                break;
            }
            case 3: arbol.mostrarRaiz(); break;
            case 4: arbol.mostrarInorden(); break;
            case 5: arbol.mostrarPreorden(); break;
            case 6: arbol.mostrarPostorden(); break;
            case 7: arbol.mostrarAltura(); break;
            case 8: arbol.mostrarNodosHoja(); break;
        }
    } while (opcion != 0);

    return 0;
}