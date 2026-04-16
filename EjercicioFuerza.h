#ifndef EJERCICIO_FUERZA_H
#define EJERCICIO_FUERZA_H

#include "Ejercicio.h"

class EjercicioFuerza : public Ejercicio {
private:
    int series;
    int repeticiones;

public:
    EjercicioFuerza(int cod, const string& nom, Intensidad intens,
                    double tiempo, const string& desc,
                    int s, int r, int semana = 0);
    ~EjercicioFuerza();

    int getSeries() const;
    int getRepeticiones() const;
    void setSeries(int s);
    void setRepeticiones(int r);

    string getTipo() const;
    void mostrar() const;
};

#endif
