#include "EjercicioCardiovascular.h"

EjercicioCardiovascular::EjercicioCardiovascular(int cod, const string& nom, Intensidad intens,
                                                 double tiempo, const string& desc,
                                                 double frecuencia, int semana)
    : Ejercicio(cod, nom, intens, tiempo, desc, semana),
      frecuenciaCardiacaObjetivo(frecuencia) {}

EjercicioCardiovascular::~EjercicioCardiovascular() {}

double EjercicioCardiovascular::getFrecuenciaCardiacaObjetivo() const {
    return frecuenciaCardiacaObjetivo;
}

void EjercicioCardiovascular::setFrecuenciaCardiacaObjetivo(double freq) {
    frecuenciaCardiacaObjetivo = freq;
}

string EjercicioCardiovascular::getTipo() const {
    return "Cardiovascular";
}

void EjercicioCardiovascular::mostrar() const {
    Ejercicio::mostrar();
    cout << "FC Objetivo    : " << frecuenciaCardiacaObjetivo << " ppm\n";
    cout << "---------------------------------\n";
}
