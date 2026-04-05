#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <string>
#include <vector>
#include "../models/Token.h"
#include "../lexer/LexicalAnalyzer.h"

// Estructuras sencillas para guardar la info procesada
struct Paciente {
    std::string nombre;
    std::string edad;
    std::string sangre;
    std::string diagnostico = "Sin diagnostico";
    std::string medicamento = "N/A";
};


class ReportGenerator {
public:
    static void generatePatientReport(const std::vector<Token>& tokens);
    static void generateMedicoReport(const std::vector<Token>& tokens);
    static void generateCitaReport(const std::vector<Token>& tokens);
    static void generateStatsReport(const std::vector<Token>& tokens);
    static void generateErrorReport(const LexicalAnalyzer& lexer);
    static void generateGraphviz(const std::vector<Token>& tokens);
};
struct DiagnosticoInfo {
    std::string nombrePaciente;
    std::string condicion;
    std::string medicamento;
};
struct Medico {
    std::string nombre;
    std::string codigo;
    std::string especialidad;
    int citasContadas = 0;
    int pacientesUnicos = 0;
};

struct Cita {
    std::string fecha;
    std::string hora;
    std::string paciente;
    std::string medico;
    std::string especialidad;
    bool tieneConflicto = false;
};

struct EspecialidadEstadistica {
    std::string nombre;
    int totalMedicos = 0;
    int totalCitas = 0;
};
#endif // REPORTGENERATOR_H
