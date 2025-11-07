#include <iostream>
#include <string>
using namespace std;

const int NUM_CALIFICACIONES = 5;

struct Direccion {
    string calle;
    int numero;
    string ciudad;
};

struct Estudiante {
    string nombre;
    int edad;
    int calificaciones[NUM_CALIFICACIONES];
    Direccion direccion;
};

void ingresarEstudiantes(Estudiante* estudiantes, int cantidad);
void mostrarEstudiantes(Estudiante* estudiantes, int cantidad);
int buscarEstudiante(Estudiante* estudiantes, int cantidad, const string& nombreBuscado);
void modificarEstudiante(Estudiante* estudiantes, int cantidad);

int main() {
    Estudiante* estudiantes = nullptr;
    int cantidad = 0;

    while (true) {
        cout << "\n--- Gestion de estudiantes ---\n";
        cout << "1) Ingresar estudiantes\n";
        cout << "2) Mostrar estudiantes\n";
        cout << "3) Buscar estudiante\n";
        cout << "4) Modificar estudiante\n";
        cout << "5) Salir\n";
        cout << "Elija una opcion: ";
        int opcion;
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Opcion invalida. Intente de nuevo.\n";
            continue;
        }
        cin.ignore();

        if (opcion == 1) {
            cout << "Ingrese la cantidad de estudiantes a registrar: ";
            int n;
            cin >> n;
            cin.ignore();
            if (n <= 0) {
                cout << "Cantidad invalida.\n";
                continue;
            }
            if (estudiantes != nullptr) {
                delete[] estudiantes;
                estudiantes = nullptr;
            }
            estudiantes = new Estudiante[n];
            cantidad = n;
            ingresarEstudiantes(estudiantes, cantidad);

        } else if (opcion == 2) {
            if (estudiantes == nullptr || cantidad == 0) {
                cout << "No hay estudiantes registrados.\n";
            } else {
                mostrarEstudiantes(estudiantes, cantidad);
            }

        } else if (opcion == 3) {
            if (estudiantes == nullptr || cantidad == 0) {
                cout << "No hay estudiantes registrados.\n";
            } else {
                cout << "Ingrese el nombre exacto a buscar: ";
                string nombre;
                getline(cin, nombre);
                int idx = buscarEstudiante(estudiantes, cantidad, nombre);
                if (idx == -1) {
                    cout << "Estudiante no encontrado.\n";
                } else {
                    cout << "\nEstudiante encontrado (pos " << idx << "):\n";
                    cout << "Nombre: " << estudiantes[idx].nombre << "\n";
                    cout << "Edad: " << estudiantes[idx].edad << "\n";
                    cout << "Direccion: " << estudiantes[idx].direccion.calle << " #"
                         << estudiantes[idx].direccion.numero << ", "
                         << estudiantes[idx].direccion.ciudad << "\n";
                    cout << "Calificaciones: ";
                    for (int j = 0; j < NUM_CALIFICACIONES; ++j) {
                        cout << estudiantes[idx].calificaciones[j];
                        if (j < NUM_CALIFICACIONES - 1) cout << ", ";
                    }
                    cout << "\n";
                }
            }

        } else if (opcion == 4) {
            if (estudiantes == nullptr || cantidad == 0) {
                cout << "No hay estudiantes registrados.\n";
            } else {
                modificarEstudiante(estudiantes, cantidad);
            }

        } else if (opcion == 5) {
            cout << "Saliendo...\n";
            break;

        } else {
            cout << "Opcion no valida. Intente de nuevo.\n";
        }
    }

    if (estudiantes != nullptr) {
        delete[] estudiantes;
    }
    return 0;
}

void ingresarEstudiantes(Estudiante* estudiantes, int cantidad) {
    for (int i = 0; i < cantidad; ++i) {
        cout << "\n--- Estudiante " << (i + 1) << " ---\n";
        cout << "Nombre: ";
        getline(cin, estudiantes[i].nombre);

        cout << "Edad: ";
        cin >> estudiantes[i].edad;
        cin.ignore();

        cout << "Direccion - calle: ";
        getline(cin, estudiantes[i].direccion.calle);

        cout << "Direccion - numero: ";
        cin >> estudiantes[i].direccion.numero;
        cin.ignore();

        cout << "Direccion - ciudad: ";
        getline(cin, estudiantes[i].direccion.ciudad);

        cout << "Ingrese " << NUM_CALIFICACIONES << " calificaciones:\n";
        for (int j = 0; j < NUM_CALIFICACIONES; ++j) {
            cout << "Calificacion " << (j + 1) << ": ";
            cin >> estudiantes[i].calificaciones[j];
        }
        cin.ignore();
    }
    cout << "\nIngreso completado.\n";
}

void mostrarEstudiantes(Estudiante* estudiantes, int cantidad) {
    cout << "\n=== Lista de Estudiantes ===\n";
    for (int i = 0; i < cantidad; ++i) {
        cout << "\nEstudiante " << (i + 1) << ":\n";
        cout << "Nombre: " << estudiantes[i].nombre << "\n";
        cout << "Edad: " << estudiantes[i].edad << "\n";
        cout << "Direccion: " << estudiantes[i].direccion.calle << " #"
             << estudiantes[i].direccion.numero << ", "
             << estudiantes[i].direccion.ciudad << "\n";
        cout << "Calificaciones: ";
        for (int j = 0; j < NUM_CALIFICACIONES; ++j) {
            cout << estudiantes[i].calificaciones[j];
            if (j < NUM_CALIFICACIONES - 1) cout << ", ";
        }
        cout << "\n";
    }
}

int buscarEstudiante(Estudiante* estudiantes, int cantidad, const string& nombreBuscado) {
    for (int i = 0; i < cantidad; ++i) {
        if (estudiantes[i].nombre == nombreBuscado) {
            return i;
        }
    }
    return -1;
}

void modificarEstudiante(Estudiante* estudiantes, int cantidad) {
    cout << "Ingrese el nombre exacto del estudiante a modificar: ";
    string objetivo;
    getline(cin, objetivo);
    int idx = buscarEstudiante(estudiantes, cantidad, objetivo);
    if (idx == -1) {
        cout << "Estudiante no encontrado.\n";
        return;
    }

    cout << "Modificando estudiante: " << estudiantes[idx].nombre << "\n";

    cout << "Nuevo nombre (enter para dejar igual): ";
    string s;
    getline(cin, s);
    if (s.size() > 0) estudiantes[idx].nombre = s;

    cout << "Nueva edad (-1 para dejar igual): ";
    int edadNueva;
    cin >> edadNueva;
    if (edadNueva != -1) estudiantes[idx].edad = edadNueva;
    cin.ignore();

    cout << "Nueva calle (enter para dejar igual): ";
    getline(cin, s);
    if (s.size() > 0) estudiantes[idx].direccion.calle = s;

    cout << "Nuevo numero de calle (0 para dejar igual): ";
    int numC;
    cin >> numC;
    if (numC != 0) estudiantes[idx].direccion.numero = numC;
    cin.ignore();

    cout << "Nueva ciudad (enter para dejar igual): ";
    getline(cin, s);
    if (s.size() > 0) estudiantes[idx].direccion.ciudad = s;

    cout << "Modificar calificaciones? (s/n): ";
    char opcion;
    cin >> opcion;
    cin.ignore();
    if (opcion == 's' || opcion == 'S') {
        for (int j = 0; j < NUM_CALIFICACIONES; ++j) {
            cout << "Nueva calificacion " << (j + 1) << " (-1 para dejar igual): ";
            int cal;
            cin >> cal;
            if (cal != -1) estudiantes[idx].calificaciones[j] = cal;
        }
        cin.ignore();
    }

    cout << "Modificacion completada.\n";
}

