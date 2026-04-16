#include "GestorEjercicios.h"

GestorEjercicios::GestorEjercicios() : siguienteCodigo(1) {}

GestorEjercicios::~GestorEjercicios() {
    for (size_t i = 0; i < catalogo.size(); i++) {
        delete catalogo[i];
    }
}

int GestorEjercicios::buscarIndice(int codigo) const {
    for (size_t i = 0; i < catalogo.size(); i++) {
        if (catalogo[i]->getCodigo() == codigo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool GestorEjercicios::fueUsadoLaSemanaAnterior(const string& cliente, int codigoEjercicio, int semanaActual) const {
    for (size_t i = 0; i < historial.size(); i++) {
        if (historial[i].cliente == cliente &&
            historial[i].codigoEjercicio == codigoEjercicio &&
            historial[i].semanaUso == semanaActual - 1) {
            return true;
        }
    }
    return false;
}

void GestorEjercicios::registrarUso(const string& cliente, int codigoEjercicio, int semanaActual) {
    bool actualizado = false;

    for (size_t i = 0; i < historial.size(); i++) {
        if (historial[i].cliente == cliente && historial[i].codigoEjercicio == codigoEjercicio) {
            historial[i].semanaUso = semanaActual;
            actualizado = true;
            break;
        }
    }

    if (!actualizado) {
        RegistroUso reg;
        reg.cliente = cliente;
        reg.codigoEjercicio = codigoEjercicio;
        reg.semanaUso = semanaActual;
        historial.push_back(reg);
    }
}

void GestorEjercicios::agregarEjercicio(Ejercicio* ej) {
    catalogo.push_back(ej);
    cout << "Ejercicio agregado correctamente.\n";
}

bool GestorEjercicios::actualizarEjercicio(int codigo, const string& nuevoNombre,
                                           Intensidad nuevaIntensidad,
                                           double nuevoTiempo,
                                           const string& nuevaDesc) {
    int indice = buscarIndice(codigo);
    if (indice == -1) {
        cout << "No se encontro el ejercicio.\n";
        return false;
    }

    catalogo[indice]->setNombre(nuevoNombre);
    catalogo[indice]->setIntensidad(nuevaIntensidad);
    catalogo[indice]->setTiempoEstimado(nuevoTiempo);
    catalogo[indice]->setDescripcion(nuevaDesc);

    cout << "Ejercicio actualizado correctamente.\n";
    return true;
}

bool GestorEjercicios::eliminarEjercicio(int codigo) {
    int indice = buscarIndice(codigo);
    if (indice == -1) {
        cout << "No se encontro el ejercicio.\n";
        return false;
    }

    delete catalogo[indice];
    for (size_t i = indice; i + 1 < catalogo.size(); i++) {
        catalogo[i] = catalogo[i + 1];
    }
    catalogo.pop_back();

    cout << "Ejercicio eliminado correctamente.\n";
    return true;
}

void GestorEjercicios::consultarEjercicio(int codigo) const {
    int indice = buscarIndice(codigo);
    if (indice == -1) {
        cout << "No se encontro el ejercicio.\n";
        return;
    }

    cout << "\n--- INFORMACION DEL EJERCICIO ---\n";
    catalogo[indice]->mostrar();
}

vector<Ejercicio*> GestorEjercicios::buscarPorIntensidad(Intensidad nivel) const {
    vector<Ejercicio*> resultados;
    for (size_t i = 0; i < catalogo.size(); i++) {
        if (catalogo[i]->getIntensidad() == nivel) {
            resultados.push_back(catalogo[i]);
        }
    }
    return resultados;
}

Rutina* GestorEjercicios::generarRutina(const string& cliente, int semana,
                                        int cantidad, Intensidad nivel,
                                        double duracionMaxima) {
    Rutina* rutina = new Rutina(cliente, semana, duracionMaxima);
    double tiempoAcumulado = 0.0;
    int agregados = 0;

    for (size_t i = 0; i < catalogo.size() && agregados < cantidad; i++) {
        Ejercicio* ej = catalogo[i];

        bool intensidadValida = (ej->getIntensidad() == nivel);
        bool noRepetidoSemanaConsecutiva = !fueUsadoLaSemanaAnterior(cliente, ej->getCodigo(), semana);
        bool cabeEnTiempo = (tiempoAcumulado + ej->getTiempoEstimado() <= duracionMaxima);

        if (intensidadValida && noRepetidoSemanaConsecutiva && cabeEnTiempo) {
            rutina->agregarEjercicio(ej);
            tiempoAcumulado += ej->getTiempoEstimado();
            ej->setSemanaUltimoUso(semana);
            registrarUso(cliente, ej->getCodigo(), semana);
            agregados++;
        }
    }

    if (agregados == 0) {
        cout << "No fue posible generar una rutina con las condiciones solicitadas.\n";
    } else if (agregados < cantidad) {
        cout << "Se genero una rutina parcial con " << agregados
             << " ejercicio(s), porque no habia suficientes opciones disponibles.\n";
    } else {
        cout << "Rutina generada correctamente.\n";
    }

    return rutina;
}

void GestorEjercicios::listarTodos() const {
    if (catalogo.empty()) {
        cout << "No hay ejercicios registrados.\n";
        return;
    }

    cout << "\n--- LISTADO DE EJERCICIOS ---\n";
    for (size_t i = 0; i < catalogo.size(); i++) {
        catalogo[i]->mostrar();
    }
}

int GestorEjercicios::getSiguienteCodigo() {
    return siguienteCodigo++;
}
