#ifndef RUTINA_H
#define RUTINA_H

#include "Ejercicio.h"
#include <vector>
using namespace std;

class Rutina {
private:
    string cliente;
    int semana;
    double duracionMaxima;
    vector<Ejercicio*> ejercicios;

public:
    Rutina(const string& cli, int sem, double durMax);
    ~Rutina();

    void agregarEjercicio(Ejercicio* ej);
    double getTiempoTotal() const;
    void mostrar() const;
};

#endif
