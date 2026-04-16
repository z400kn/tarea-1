#include <iostream>
#include <string>
#include <vector>
#include "GestorEjercicios.h"
#include "EjercicioCardiovascular.h"
#include "EjercicioFuerza.h"
#include "Rutina.h"
using namespace std;

Intensidad pedirIntensidad() {
    cout << "Seleccione intensidad:\n";
    cout << "  1. Basico\n";
    cout << "  2. Intermedio\n";
    cout << "  3. Avanzado\n";
    cout << "  4. Alto Rendimiento\n";
    cout << "Opcion: ";

    int op;
    cin >> op;
    cin.ignore();

    switch (op) {
        case 1: return BASICO;
        case 2: return INTERMEDIO;
        case 3: return AVANZADO;
        case 4: return ALTO_RENDIMIENTO;
        default:
            cout << "Opcion invalida. Se usara Basico.\n";
            return BASICO;
    }
}

void crearEjercicio(GestorEjercicios& gestor) {
    cout << "\n--- CREAR EJERCICIO ---\n";
    cout << "Tipo (1=Cardiovascular, 2=Fuerza): ";

    int tipo;
    cin >> tipo;
    cin.ignore();

    string nom, desc;
    double tiempo;
    int semana;

    cout << "Nombre: ";
    getline(cin, nom);
    Intensidad intens = pedirIntensidad();
    cout << "Tiempo estimado (min): ";
    cin >> tiempo;
    cin.ignore();
    cout << "Descripcion: ";
    getline(cin, desc);
    cout << "Semana ultimo uso (0 si nunca se ha usado): ";
    cin >> semana;
    cin.ignore();

    int cod = gestor.getSiguienteCodigo();

    if (tipo == 1) {
        double fc;
        cout << "Frecuencia cardiaca objetivo (ppm): ";
        cin >> fc;
        cin.ignore();
        gestor.agregarEjercicio(new EjercicioCardiovascular(cod, nom, intens, tiempo, desc, fc, semana));
    } else if (tipo == 2) {
        int s, r;
        cout << "Series: ";
        cin >> s;
        cin.ignore();
        cout << "Repeticiones: ";
        cin >> r;
        cin.ignore();
        gestor.agregarEjercicio(new EjercicioFuerza(cod, nom, intens, tiempo, desc, s, r, semana));
    } else {
        cout << "Tipo invalido.\n";
    }
}

void actualizarEjercicio(GestorEjercicios& gestor) {
    cout << "\n--- ACTUALIZAR EJERCICIO ---\n";

    int cod;
    cout << "Codigo del ejercicio: ";
    cin >> cod;
    cin.ignore();

    string nom, desc;
    double tiempo;

    cout << "Nuevo nombre: ";
    getline(cin, nom);
    Intensidad intens = pedirIntensidad();
    cout << "Nuevo tiempo (min): ";
    cin >> tiempo;
    cin.ignore();
    cout << "Nueva descripcion: ";
    getline(cin, desc);

    gestor.actualizarEjercicio(cod, nom, intens, tiempo, desc);
}

void generarRutina(GestorEjercicios& gestor) {
    cout << "\n--- GENERAR RUTINA ---\n";

    string cliente;
    int semana, cantidad;
    double durMax;

    cout << "Nombre del cliente: ";
    getline(cin, cliente);
    cout << "Semana actual: ";
    cin >> semana;
    cin.ignore();
    cout << "Cantidad de ejercicios: ";
    cin >> cantidad;
    cin.ignore();
    Intensidad nivel = pedirIntensidad();
    cout << "Duracion maxima (min): ";
    cin >> durMax;
    cin.ignore();

    Rutina* rutina = gestor.generarRutina(cliente, semana, cantidad, nivel, durMax);
    rutina->mostrar();
    delete rutina;
}

void buscarPorIntensidad(GestorEjercicios& gestor) {
    cout << "\n--- BUSCAR POR INTENSIDAD ---\n";
    Intensidad nivel = pedirIntensidad();

    vector<Ejercicio*> res = gestor.buscarPorIntensidad(nivel);
    if (res.empty()) {
        cout << "No se encontraron ejercicios con esa intensidad.\n";
        return;
    }

    cout << "Ejercicios encontrados: " << res.size() << "\n";
    for (size_t i = 0; i < res.size(); i++) {
        res[i]->mostrar();
    }
}

void mostrarMenu() {
    cout << "\n========================================\n";
    cout << "  SISTEMA DE RUTINAS DE ENTRENAMIENTO\n";
    cout << "========================================\n";
    cout << "  1. Crear ejercicio\n";
    cout << "  2. Actualizar ejercicio\n";
    cout << "  3. Eliminar ejercicio\n";
    cout << "  4. Consultar ejercicio por codigo\n";
    cout << "  5. Buscar ejercicios por intensidad\n";
    cout << "  6. Listar todos los ejercicios\n";
    cout << "  7. Generar rutina de entrenamiento\n";
    cout << "  0. Salir\n";
    cout << "Opcion: ";
}

int main() {
    GestorEjercicios gestor;

    gestor.agregarEjercicio(new EjercicioCardiovascular(
        gestor.getSiguienteCodigo(),
        "Trote continuo", INTERMEDIO, 30,
        "Correr a ritmo moderado manteniendo respiracion constante.", 140, 0));

    gestor.agregarEjercicio(new EjercicioFuerza(
        gestor.getSiguienteCodigo(),
        "Sentadilla con barra", AVANZADO, 15,
        "Descender con espalda recta hasta 90 grados de flexion de rodilla.", 4, 8, 0));

    gestor.agregarEjercicio(new EjercicioCardiovascular(
        gestor.getSiguienteCodigo(),
        "Salto de cuerda", BASICO, 10,
        "Saltar con cuerda a ritmo constante.", 110, 0));

    gestor.agregarEjercicio(new EjercicioFuerza(
        gestor.getSiguienteCodigo(),
        "Press banca", INTERMEDIO, 12,
        "Empuje horizontal con barra sobre el pecho.", 4, 10, 0));

    gestor.agregarEjercicio(new EjercicioCardiovascular(
        gestor.getSiguienteCodigo(),
        "Bicicleta estatica", INTERMEDIO, 20,
        "Pedaleo continuo a intensidad moderada.", 135, 0));

    gestor.agregarEjercicio(new EjercicioFuerza(
        gestor.getSiguienteCodigo(),
        "Peso muerto rumano", INTERMEDIO, 18,
        "Descenso controlado con enfasis en cadena posterior.", 3, 12, 0));

    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1:
                crearEjercicio(gestor);
                break;
            case 2:
                actualizarEjercicio(gestor);
                break;
            case 3: {
                int cod;
                cout << "Codigo a eliminar: ";
                cin >> cod;
                cin.ignore();
                gestor.eliminarEjercicio(cod);
                break;
            }
            case 4: {
                int cod;
                cout << "Codigo a consultar: ";
                cin >> cod;
                cin.ignore();
                gestor.consultarEjercicio(cod);
                break;
            }
            case 5:
                buscarPorIntensidad(gestor);
                break;
            case 6:
                gestor.listarTodos();
                break;
            case 7:
                generarRutina(gestor);
                break;
            case 0:
                cout << "Hasta luego.\n";
                break;
            default:
                cout << "Opcion invalida.\n";
                break;
        }
    } while (opcion != 0);

    return 0;
}
