#ifndef NOTA_H
#define NOTA_H
#include <string>

struct Nota {
    int carnet;
    int codigoCurso;
    double nota;
    std::string ciclo;
    int anio;

    Nota(int c, int cod, double n, const std::string& cic, int a)
        : carnet(c), codigoCurso(cod), nota(n), ciclo(cic), anio(a) {}

    // Método para saber si aprobó 
    bool estaAprobado() const {
        return nota >= 61.0;
    }
};
#endif