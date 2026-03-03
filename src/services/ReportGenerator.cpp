#include "ReportGenerator.h"
#include "Statistics.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <map>
#include <set>

std::string ReportGenerator::htmlCabecera(const std::string& titulo) {
    return R"(<html>
<head>
    <title>)" + titulo + R"(</title>
    <style>
        /* Un borde negro simple para que la tabla se entienda */
        table, th, td { 
            border: 1px solid black; 
            border-collapse: collapse; 
        }
        th, td { 
            padding: 5px; 
            text-align: center;
        }
    </style>
</head>
<body>
    <h1>)" + titulo + R"(</h1>
    <hr>
)";
}

std::string ReportGenerator::htmlPie() {
    
    return R"(</body>
</html>)";
}

std::string ReportGenerator::formatDouble(double valor, int decimales) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(decimales) << valor;
    return oss.str();
}

void ReportGenerator::generarReporte1_EstadisticasPorCurso(const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida) {
    std::ofstream archivo(rutaSalida);
    if (!archivo.is_open()) return;

    archivo << htmlCabecera("Reporte 1 - Estadísticas por Curso");
    archivo << "<table><tr><th>Código</th><th>Curso</th><th>Estudiantes</th><th>Promedio</th><th>Máxima</th><th>Mínima</th><th>Desviación</th><th>Mediana</th></tr>";

    for (const auto& curso : cursos) {
        std::vector<double> notasCurso;
        for (const auto& n : notas) if (n.codigoCurso == curso.codigo) notasCurso.push_back(n.nota);
        if (notasCurso.empty()) continue;

        archivo << "<tr><td>" << curso.codigo << "</td><td>" << curso.nombre << "</td><td>" << notasCurso.size() << "</td>"
                << "<td>" << formatDouble(Statistics::media(notasCurso)) << "</td>"
                << "<td>" << formatDouble(Statistics::maximo(notasCurso)) << "</td>"
                << "<td>" << formatDouble(Statistics::minimo(notasCurso)) << "</td>"
                << "<td>" << formatDouble(Statistics::desviacionEstandar(notasCurso)) << "</td>"
                << "<td>" << formatDouble(Statistics::mediana(notasCurso)) << "</td></tr>";
    }
    archivo << "</table>" << htmlPie();
    archivo.close();
    std::cout << "-> Reporte 1 generado con éxito.\n";
}

void ReportGenerator::generarReporte2_RendimientoEstudiante(const std::vector<Estudiante>& estudiantes, const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida) {
    std::ofstream archivo(rutaSalida);
    if (!archivo.is_open()) return;

    archivo << htmlCabecera("Reporte 2 - Rendimiento por Estudiante");
    archivo << "<table><tr><th>Carnet</th><th>Nombre</th><th>Carrera</th><th>Promedio</th><th>Aprobados</th><th>Reprobados</th><th>Créditos</th></tr>";

    for (const auto& est : estudiantes) {
        std::vector<double> notasEst;
        int aprobados = 0, reprobados = 0, creditos = 0;

        for (const auto& n : notas) {
            if (n.carnet == est.carnet) {
                notasEst.push_back(n.nota);
                if (n.estaAprobado()) {
                    aprobados++;
                    for (const auto& c : cursos) if (c.codigo == n.codigoCurso) creditos += c.creditos;
                } else {
                    reprobados++;
                }
            }
        }
        if (notasEst.empty()) continue;

        archivo << "<tr><td>" << est.carnet << "</td><td>" << est.nombreCompleto() << "</td><td>" << est.carrera << "</td>"
                << "<td>" << formatDouble(Statistics::media(notasEst)) << "</td>"
                << "<td>" << aprobados << "</td><td>" << reprobados << "</td><td>" << creditos << "</td></tr>";
    }
    archivo << "</table>" << htmlPie();
    archivo.close();
    std::cout << "-> Reporte 2 generado con éxito.\n";
}

void ReportGenerator::generarReporte3_Top10Estudiantes(const std::vector<Estudiante>& estudiantes, const std::vector<Nota>& notas, const std::string& rutaSalida) {
    struct EstProm { const Estudiante* est; double prom; };
    std::vector<EstProm> lista;

    for (const auto& est : estudiantes) {
        std::vector<double> notasEst;
        for (const auto& n : notas) if (n.carnet == est.carnet) notasEst.push_back(n.nota);
        if (!notasEst.empty()) lista.push_back({&est, Statistics::media(notasEst)});
    }

    std::sort(lista.begin(), lista.end(), [](const EstProm& a, const EstProm& b) { return a.prom > b.prom; });

    std::ofstream archivo(rutaSalida);
    if (!archivo.is_open()) return;

    archivo << htmlCabecera("Reporte 3 - Top 10 Mejores Estudiantes");
    archivo << "<table><tr><th>Posición</th><th>Carnet</th><th>Nombre</th><th>Promedio</th></tr>";

    int limite = std::min((int)lista.size(), 10);
    for (int i = 0; i < limite; i++) {
        archivo << "<tr><td>" << (i+1) << "</td><td>" << lista[i].est->carnet << "</td><td>" << lista[i].est->nombreCompleto() << "</td><td>" << formatDouble(lista[i].prom) << "</td></tr>";
    }
    archivo << "</table>" << htmlPie();
    archivo.close();
    std::cout << "-> Reporte 3 generado con éxito.\n";
}

void ReportGenerator::generarReporte4_IndiceReprobacion(const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida) {
    struct InfoRep { const Curso* c; int total, aprobados, reprobados; double pct; };
    std::vector<InfoRep> lista;

    for (const auto& c : cursos) {
        int tot = 0, ap = 0, rep = 0;
        for (const auto& n : notas) {
            if (n.codigoCurso == c.codigo) {
                tot++;
                if (n.estaAprobado()) ap++; else rep++;
            }
        }
        if (tot > 0) lista.push_back({&c, tot, ap, rep, (static_cast<double>(rep) / tot) * 100.0});
    }

    std::sort(lista.begin(), lista.end(), [](const InfoRep& a, const InfoRep& b) { return a.pct > b.pct; });

    std::ofstream archivo(rutaSalida);
    if (!archivo.is_open()) return;

    archivo << htmlCabecera("Reporte 4 - Índice de Reprobación");
    archivo << "<table><tr><th>Curso</th><th>Total</th><th>Aprobados</th><th>Reprobados</th><th>% Reprobación</th></tr>";

    for (const auto& info : lista) {
        archivo << "<tr><td>" << info.c->nombre << "</td><td>" << info.total << "</td><td>" << info.aprobados << "</td><td>" << info.reprobados << "</td><td>" << formatDouble(info.pct) << "%</td></tr>";
    }
    archivo << "</table>" << htmlPie();
    archivo.close();
    std::cout << "-> Reporte 4 generado con éxito.\n";
}

void ReportGenerator::generarReporte5_AnalisisPorCarrera(const std::vector<Estudiante>& estudiantes, const std::vector<Curso>& cursos, const std::vector<Nota>& notas, const std::string& rutaSalida) {
    std::set<std::string> carreras;
    for (const auto& e : estudiantes) carreras.insert(e.carrera);

    std::ofstream archivo(rutaSalida);
    if (!archivo.is_open()) return;

    archivo << htmlCabecera("Reporte 5 - Análisis por Carrera");
    for (const auto& carrera : carreras) {
        std::vector<double> notasCarrera;
        int numEst = 0;
        for (const auto& e : estudiantes) {
            if (e.carrera == carrera) {
                numEst++;
                for (const auto& n : notas) if (n.carnet == e.carnet) notasCarrera.push_back(n.nota);
            }
        }
        archivo << "<h2>Carrera: " << carrera << "</h2>";
        archivo << "<p>Estudiantes registrados: " << numEst << " | Promedio General: " << (notasCarrera.empty() ? 0 : Statistics::media(notasCarrera)) << "</p><hr>";
    }
    archivo << htmlPie();
    archivo.close();
    std::cout << "-> Reporte 5 generado con éxito.\n";
}