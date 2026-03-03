#include <iostream>
#include <vector>
#include <limits>
#include "models/Estudiante.h"
#include "models/Curso.h"
#include "models/Nota.h"
#include "services/FileReader.h"
#include "services/ReportGenerator.h"

using namespace std;

void mostrarMenu() {
    cout << "\n======================================" << endl;
    cout << "SISTEMA DE ANÁLISIS ACADÉMICO" << endl;
    cout << "======================================" << endl;
    cout << "1. Cargar archivo de estudiantes" << endl;
    cout << "2. Cargar archivo de cursos" << endl;
    cout << "3. Cargar archivo de notas" << endl;
    cout << "4. Generar Reporte: Estadísticas por Curso" << endl;
    cout << "5. Generar Reporte: Rendimiento por Estudiante" << endl;
    cout << "6. Generar Reporte: Top 10 Mejores Estudiantes" << endl;
    cout << "7. Generar Reporte: Cursos con Mayor Reprobación" << endl;
    cout << "8. Generar Reporte: Análisis por Carrera" << endl;
    cout << "9. Salir" << endl;
    cout << "Seleccione una opción: "; 
}

int main() {
    vector<Estudiante> estudiantes;
    vector<Curso> cursos;
    vector<Nota> notas;
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion) {
            case 1:
                estudiantes = FileReader::leerEstudiantes("data/estudiantes.lfp");
                cout << "-> Estudiantes cargados: " << estudiantes.size() << endl;
                break;
            case 2:
                cursos = FileReader::leerCursos("data/cursos.lfp");
                cout << "-> Cursos cargados: " << cursos.size() << endl;
                break;
            case 3:
                notas = FileReader::leerNotas("data/notas.lfp");
                cout << "-> Notas cargadas: " << notas.size() << endl;
                break;
            case 4:
                if (cursos.empty() || notas.empty()) { cout << "-> Faltan cargar datos." << endl; break; }
                ReportGenerator::generarReporte1_EstadisticasPorCurso(cursos, notas, "reportes/reporte1.html");
                break;
            case 5:
                if (estudiantes.empty() || cursos.empty() || notas.empty()) { cout << "-> Faltan cargar datos." << endl; break; }
                ReportGenerator::generarReporte2_RendimientoEstudiante(estudiantes, cursos, notas, "reportes/reporte2.html");
                break;
            case 6:
                if (estudiantes.empty() || notas.empty()) { cout << "-> Faltan cargar datos." << endl; break; }
                ReportGenerator::generarReporte3_Top10Estudiantes(estudiantes, notas, "reportes/reporte3.html");
                break;
            case 7:
                if (cursos.empty() || notas.empty()) { cout << "-> Faltan cargar datos." << endl; break; }
                ReportGenerator::generarReporte4_IndiceReprobacion(cursos, notas, "reportes/reporte4.html");
                break;
            case 8:
                if (estudiantes.empty() || cursos.empty() || notas.empty()) { cout << "-> Faltan cargar datos." << endl; break; }
                ReportGenerator::generarReporte5_AnalisisPorCarrera(estudiantes, cursos, notas, "reportes/reporte5.html");
                break;
            case 9:
                cout << "-> Saliendo del sistema..." << endl;
                break;
            default:
                cout << "-> Opción inválida." << endl;
        }
    } while (opcion != 9);

    return 0;
}