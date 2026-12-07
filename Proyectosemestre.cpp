#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct AristaTransaccion {
    int cuentaDestino;
    string tipoOperacion;
    double monto;
    AristaTransaccion* siguiente;

    AristaTransaccion(int dest, string tipo, double m)
        : cuentaDestino(dest), tipoOperacion(tipo), monto(m), siguiente(nullptr) {}
};

struct VerticeCuenta {
    int numeroCuenta;
    AristaTransaccion* listaAdyacencia;
    VerticeCuenta* siguienteVertice;

    VerticeCuenta(int num)
        : numeroCuenta(num), listaAdyacencia(nullptr), siguienteVertice(nullptr) {}
};

class GrafoTransacciones {
private:
    VerticeCuenta* cabeza;

    VerticeCuenta* buscarVertice(int numeroCuenta) {
        VerticeCuenta* actual = cabeza;
        while (actual != nullptr) {
            if (actual->numeroCuenta == numeroCuenta) return actual;
            actual = actual->siguienteVertice;
        }
        return nullptr;
    }

public:
    GrafoTransacciones() : cabeza(nullptr) {}

    void agregarVertice(int numeroCuenta) {
        if (buscarVertice(numeroCuenta) == nullptr) {
            VerticeCuenta* nuevo = new VerticeCuenta(numeroCuenta);
            nuevo->siguienteVertice = cabeza;
            cabeza = nuevo;
        }
    }

    void registrarMovimiento(int origen, int destino, string tipo, double monto) {
        VerticeCuenta* vOrigen = buscarVertice(origen);
        if (vOrigen != nullptr) {
            AristaTransaccion* nueva = new AristaTransaccion(destino, tipo, monto);
            nueva->siguiente = vOrigen->listaAdyacencia;
            vOrigen->listaAdyacencia = nueva;
        }
    }

    void mostrarHistorial(int numeroCuenta) {
        VerticeCuenta* v = buscarVertice(numeroCuenta);
        cout << "\n--- Grafo de Movimientos (Cuenta " << numeroCuenta << ") ---\n";
        if (v == nullptr || v->listaAdyacencia == nullptr) {
            cout << "Sin movimientos registrados.\n";
            return;
        }
        AristaTransaccion* arista = v->listaAdyacencia;
        while (arista != nullptr) {
            cout << "-> [" << arista->tipoOperacion << "] Monto: $"
                 << fixed << setprecision(2) << arista->monto
                 << " | Nodo Destino: " << arista->cuentaDestino << "\n";
            arista = arista->siguiente;
        }
    }
};

struct NodoCuenta {
    int numeroCuenta;
    string titular;
    double saldo;
    NodoCuenta* izquierda;
    NodoCuenta* derecha;

    NodoCuenta(int num, string tit, double sal)
        : numeroCuenta(num), titular(tit), saldo(sal), izquierda(nullptr), derecha(nullptr) {}
};

class ArbolCuentas {
private:
    NodoCuenta* raiz;

    NodoCuenta* insertarRec(NodoCuenta* actual, int num, string titular, double saldo) {
        if (actual == nullptr) return new NodoCuenta(num, titular, saldo);
        if (num < actual->numeroCuenta) {
            actual->izquierda = insertarRec(actual->izquierda, num, titular, saldo);
        } else if (num > actual->numeroCuenta) {
            actual->derecha = insertarRec(actual->derecha, num, titular, saldo);
        }
        return actual;
    }

    NodoCuenta* buscarRec(NodoCuenta* actual, int num) {
        if (actual == nullptr || actual->numeroCuenta == num) return actual;
        if (num < actual->numeroCuenta) return buscarRec(actual->izquierda, num);
        return buscarRec(actual->derecha, num);
    }

public:
    ArbolCuentas() : raiz(nullptr) {}

    void insertar(int num, string titular, double saldo) {
        raiz = insertarRec(raiz, num, titular, saldo);
    }

    NodoCuenta* buscar(int num) {
        return buscarRec(raiz, num);
    }
};

int main() {
    ArbolCuentas arbolCuentas;
    GrafoTransacciones grafo;

    arbolCuentas.insertar(1002, "Ana Gomez", 500.0);
    grafo.agregarVertice(1002);
    arbolCuentas.insertar(1001, "Carlos Ruiz", 500.0);
    grafo.agregarVertice(1001);
    arbolCuentas.insertar(1003, "Luis Perez", 500.0);
    grafo.agregarVertice(1003);

    int numCuenta;
    cout << "=== BIENVENIDO AL CAJERO VIRTUAL (ARBOLES Y GRAFOS) ===\n";
    cout << "Ingrese su numero de cuenta (Ej: 1001, 1002, 1003) o cree una nueva: ";
    cin >> numCuenta;

    NodoCuenta* cuentaActual = arbolCuentas.buscar(numCuenta);
    if (cuentaActual == nullptr) {
        string nombre;
        cout << "Cuenta no encontrada. Ingrese su nombre para registrarla: ";
        cin.ignore();
        getline(cin, nombre);
        arbolCuentas.insertar(numCuenta, nombre, 0.0);
        grafo.agregarVertice(numCuenta);
        cuentaActual = arbolCuentas.buscar(numCuenta);
        cout << "Cuenta creada exitosamente en el Arbol.\n";
    }

    int opcion;
    do {
        cout << "\nHola, " << cuentaActual->titular << " | Cuenta: " << cuentaActual->numeroCuenta << "\n";
        cout << "1. Consultar Saldo\n";
        cout << "2. Ingresar Dinero (Deposito)\n";
        cout << "3. Retirar Dinero\n";
        cout << "4. Transferir a otra cuenta (Arista dirigida)\n";
        cout << "5. Ver Historial en Grafo\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Saldo disponible: $" << fixed << setprecision(2) << cuentaActual->saldo << "\n";
                break;
            case 2: {
                double dep;
                cout << "Monto a ingresar: $";
                cin >> dep;
                if (dep > 0) {
                    cuentaActual->saldo += dep;
                    grafo.registrarMovimiento(cuentaActual->numeroCuenta, cuentaActual->numeroCuenta, "DEPOSITO", dep);
                    cout << "Deposito realizado.\n";
                } else {
                    cout << "Monto invalido.\n";
                }
                break;
            }
            case 3: {
                double ret;
                cout << "Monto a retirar: $";
                cin >> ret;
                if (ret > 0 && ret <= cuentaActual->saldo) {
                    cuentaActual->saldo -= ret;
                    grafo.registrarMovimiento(cuentaActual->numeroCuenta, cuentaActual->numeroCuenta, "RETIRO", ret);
                    cout << "Retiro exitoso.\n";
                } else {
                    cout << "Fondos insuficientes o monto invalido.\n";
                }
                break;
            }
            case 4: {
                int destino;
                cout << "Numero de cuenta destino: ";
                cin >> destino;
                NodoCuenta* nodoDestino = arbolCuentas.buscar(destino);
                if (nodoDestino == nullptr) {
                    cout << "La cuenta destino no existe en el arbol.\n";
                } else {
                    double trans;
                    cout << "Monto a transferir: $";
                    cin >> trans;
                    if (trans > 0 && trans <= cuentaActual->saldo) {
                        cuentaActual->saldo -= trans;
                        nodoDestino->saldo += trans;
                        grafo.registrarMovimiento(cuentaActual->numeroCuenta, destino, "TRANSFERENCIA", trans);
                        cout << "Transferencia completada hacia " << nodoDestino->titular << "\n";
                    } else {
                        cout << "Saldo insuficiente.\n";
                    }
                }
                break;
            }
            case 5:
                grafo.mostrarHistorial(cuentaActual->numeroCuenta);
                break;
            case 0:
                cout << "Gracias por usar el cajero.\n";
                break;
            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    return 0;
}