#ifndef EJERCICIO_H
#define EJERCICIO_H

#include <iostream>
#include <string>
using namespace std;

enum Intensidad {
    BASICO = 1,
    INTERMEDIO,
    AVANZADO,
    ALTO_RENDIMIENTO
};

string intensidadATexto(Intensidad intensidad);

class Ejercicio {
protected:
    int codigo;
    string nombre;
    Intensidad intensidad;
    double tiempoEstimado;
    string descripcion;
    int semanaUltimoUso;

public:
    Ejercicio(int cod, const string& nom, Intensidad intens,
              double tiempo, const string& desc, int semana = 0);
    virtual ~Ejercicio();

    int getCodigo() const;
    string getNombre() const;
    Intensidad getIntensidad() const;
    double getTiempoEstimado() const;
    string getDescripcion() const;
    int getSemanaUltimoUso() const;

    void setNombre(const string& nuevoNombre);
    void setIntensidad(Intensidad nuevaIntensidad);
    void setTiempoEstimado(double nuevoTiempo);
    void setDescripcion(const string& nuevaDescripcion);
    void setSemanaUltimoUso(int nuevaSemana);

    virtual string getTipo() const = 0;
    virtual void mostrar() const;
};

#endif
