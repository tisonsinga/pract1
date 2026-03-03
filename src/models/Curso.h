#ifndef CURSO_H
#define CURSO_H
#include <string>

struct Curso {
    int codigo;
    std::string nombre;
    int creditos;
    int semestre;
    std::string carrera;

    Curso(int cod, const std::string& n, int cred, int sem, const std::string& car)
        : codigo(cod), nombre(n), creditos(cred), semestre(sem), carrera(car) {}
};
#endif