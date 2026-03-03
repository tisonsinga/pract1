#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include <string>
#include <vector>
#include "../models/Estudiante.h"
#include "../models/Curso.h"
#include "../models/Nota.h"

class ReportGenerator {
public:
    static void generarReporte1_EstadisticasPorCurso(const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida);
    static void generarReporte2_RendimientoEstudiante(const std::vector<Estudiante>& estudiantes, const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida);
    static void generarReporte3_Top10Estudiantes(const std::vector<Estudiante>& estudiantes, const std::vector<Nota>& notas, const std::string& rutaSalida);
    static void generarReporte4_IndiceReprobacion(const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida);
    static void generarReporte5_AnalisisPorCarrera(const std::vector<Estudiante>& estudiantes, const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida);

private:
    ReportGenerator() = delete;
    static std::string htmlCabecera(const std::string& titulo);
    static std::string htmlPie();
    static std::string formatDouble(double valor, int decimales = 2);
};

#endif