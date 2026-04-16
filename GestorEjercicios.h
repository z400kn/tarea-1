#ifndef GESTOR_EJERCICIOS_H
#define GESTOR_EJERCICIOS_H

#include "Ejercicio.h"
#include "Rutina.h"
#include <vector>
using namespace std;

struct RegistroUso {
    string cliente;
    int codigoEjercicio;
    int semanaUso;
};

class GestorEjercicios {
private:
    vector<Ejercicio*> catalogo;
    vector<RegistroUso> historial;
    int siguienteCodigo;

    int buscarIndice(int codigo) const;
    bool fueUsadoLaSemanaAnterior(const string& cliente, int codigoEjercicio, int semanaActual) const;
    void registrarUso(const string& cliente, int codigoEjercicio, int semanaActual);

public:
    GestorEjercicios();
    ~GestorEjercicios();

    void agregarEjercicio(Ejercicio* ej);
    bool actualizarEjercicio(int codigo, const string& nuevoNombre,
                             Intensidad nuevaIntensidad,
                             double nuevoTiempo,
                             const string& nuevaDesc);
    bool eliminarEjercicio(int codigo);
    void consultarEjercicio(int codigo) const;
    vector<Ejercicio*> buscarPorIntensidad(Intensidad nivel) const;
    Rutina* generarRutina(const string& cliente, int semana,
                          int cantidad, Intensidad nivel,
                          double duracionMaxima);
    void listarTodos() const;
    int getSiguienteCodigo();
};

#endif
