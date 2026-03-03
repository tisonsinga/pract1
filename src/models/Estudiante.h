#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H
#include <string>

struct Estudiante {
    int carnet;
    std::string nombre;
    std::string apellido;
    std::string carrera;
    int semestre;

    // Constructor
    Estudiante(int c, const std::string& n, const std::string& a, const std::string& car, int sem)
        : carnet(c), nombre(n), apellido(a), carrera(car), semestre(sem) {}

    // Método útil para los reportes
    std::string nombreCompleto() const {
        return nombre + " " + apellido;
    }
};
#endif