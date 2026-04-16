#include "EjercicioFuerza.h"

EjercicioFuerza::EjercicioFuerza(int cod, const string& nom, Intensidad intens,
                                 double tiempo, const string& desc,
                                 int s, int r, int semana)
    : Ejercicio(cod, nom, intens, tiempo, desc, semana),
      series(s), repeticiones(r) {}

EjercicioFuerza::~EjercicioFuerza() {}

int EjercicioFuerza::getSeries() const { return series; }
int EjercicioFuerza::getRepeticiones() const { return repeticiones; }
void EjercicioFuerza::setSeries(int s) { series = s; }
void EjercicioFuerza::setRepeticiones(int r) { repeticiones = r; }

string EjercicioFuerza::getTipo() const {
    return "Fuerza";
}

void EjercicioFuerza::mostrar() const {
    Ejercicio::mostrar();
    cout << "Series         : " << series << "\n";
    cout << "Repeticiones   : " << repeticiones << "\n";
    cout << "---------------------------------\n";
}
