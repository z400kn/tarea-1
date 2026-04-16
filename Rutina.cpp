#include "Rutina.h"

Rutina::Rutina(const string& cli, int sem, double durMax)
    : cliente(cli), semana(sem), duracionMaxima(durMax) {}

Rutina::~Rutina() {}

void Rutina::agregarEjercicio(Ejercicio* ej) {
    ejercicios.push_back(ej);
}

double Rutina::getTiempoTotal() const {
    double total = 0.0;
    for (size_t i = 0; i < ejercicios.size(); i++) {
        total += ejercicios[i]->getTiempoEstimado();
    }
    return total;
}

void Rutina::mostrar() const {
    cout << "=================================\n";
    cout << "  RUTINA DE ENTRENAMIENTO\n";
    cout << "=================================\n";
    cout << "Cliente         : " << cliente << "\n";
    cout << "Semana          : " << semana << "\n";
    cout << "Duracion maxima : " << duracionMaxima << " min\n";
    cout << "Ejercicios      : " << ejercicios.size() << "\n";
    cout << "---------------------------------\n";

    for (size_t i = 0; i < ejercicios.size(); i++) {
        ejercicios[i]->mostrar();
    }

    cout << "TIEMPO TOTAL    : " << getTiempoTotal() << " min\n";
    cout << "=================================\n";
}
