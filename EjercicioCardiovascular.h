#ifndef EJERCICIO_CARDIOVASCULAR_H
#define EJERCICIO_CARDIOVASCULAR_H

#include "Ejercicio.h"

class EjercicioCardiovascular : public Ejercicio {
private:
    double frecuenciaCardiacaObjetivo;

public:
    EjercicioCardiovascular(int cod, const string& nom, Intensidad intens,
                            double tiempo, const string& desc,
                            double frecuencia, int semana = 0);
    ~EjercicioCardiovascular();

    double getFrecuenciaCardiacaObjetivo() const;
    void setFrecuenciaCardiacaObjetivo(double freq);

    string getTipo() const;
    void mostrar() const;
};

#endif
