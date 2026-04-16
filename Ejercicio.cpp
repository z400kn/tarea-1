#include "Ejercicio.h"

string intensidadATexto(Intensidad intensidad) {
    switch (intensidad) {
        case BASICO: return "Basico";
        case INTERMEDIO: return "Intermedio";
        case AVANZADO: return "Avanzado";
        case ALTO_RENDIMIENTO: return "Alto Rendimiento";
        default: return "Desconocida";
    }
}

Ejercicio::Ejercicio(int cod, const string& nom, Intensidad intens,
                     double tiempo, const string& desc, int semana)
    : codigo(cod), nombre(nom), intensidad(intens),
      tiempoEstimado(tiempo), descripcion(desc), semanaUltimoUso(semana) {}

Ejercicio::~Ejercicio() {}

int Ejercicio::getCodigo() const { return codigo; }
string Ejercicio::getNombre() const { return nombre; }
Intensidad Ejercicio::getIntensidad() const { return intensidad; }
double Ejercicio::getTiempoEstimado() const { return tiempoEstimado; }
string Ejercicio::getDescripcion() const { return descripcion; }
int Ejercicio::getSemanaUltimoUso() const { return semanaUltimoUso; }

void Ejercicio::setNombre(const string& nuevoNombre) { nombre = nuevoNombre; }
void Ejercicio::setIntensidad(Intensidad nuevaIntensidad) { intensidad = nuevaIntensidad; }
void Ejercicio::setTiempoEstimado(double nuevoTiempo) { tiempoEstimado = nuevoTiempo; }
void Ejercicio::setDescripcion(const string& nuevaDescripcion) { descripcion = nuevaDescripcion; }
void Ejercicio::setSemanaUltimoUso(int nuevaSemana) { semanaUltimoUso = nuevaSemana; }

void Ejercicio::mostrar() const {
    cout << "Codigo         : " << codigo << "\n";
    cout << "Nombre         : " << nombre << "\n";
    cout << "Tipo           : " << getTipo() << "\n";
    cout << "Intensidad     : " << intensidadATexto(intensidad) << "\n";
    cout << "Tiempo estimado: " << tiempoEstimado << " min\n";
    cout << "Descripcion    : " << descripcion << "\n";
    cout << "Ultimo uso     : Semana " << semanaUltimoUso << "\n";
}
