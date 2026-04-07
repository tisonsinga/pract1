#include "ReportGenerator.h"
#include <fstream>
#include <QDebug>
#include <map>
#include <set>
#include <algorithm>


void ReportGenerator::generatePatientReport(const std::vector<Token>& tokens) {
    std::vector<Paciente> listaPacientes;
    std::vector<DiagnosticoInfo> listaDiagnosticos;

    // Extraer pacientes y diagnósticos por separado
    for (size_t i = 0; i < tokens.size(); ++i) {
        // Extraer Pacientes
        if (tokens[i].lexeme == "paciente") {
            Paciente p;
            if (i + 2 < tokens.size()) p.nombre = tokens[i+2].lexeme;
            for (size_t j = i; j < i + 15 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "edad") p.edad = tokens[j+2].lexeme;
                if (tokens[j].lexeme == "tipo_sangre") p.sangre = tokens[j+2].lexeme;
            }
            listaPacientes.push_back(p);
        }

        // Extraer Diagnósticos
        if (tokens[i].lexeme == "diagnostico") {
            DiagnosticoInfo d;
            if (i + 2 < tokens.size()) d.nombrePaciente = tokens[i+2].lexeme;
            for (size_t j = i; j < i + 40 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "condicion") d.condicion = tokens[j+2].lexeme;
                if (tokens[j].lexeme == "medicamento") d.medicamento = tokens[j+2].lexeme;
            }
            listaDiagnosticos.push_back(d);
        }
    }

    //  Asignar diagnósticos a sus respectivos pacientes
    for (auto& p : listaPacientes) {
        for (const auto& d : listaDiagnosticos) {
            // Comparamos nombres (quitando comillas si fuera necesario)
            if (p.nombre == d.nombrePaciente) {
                p.diagnostico = d.condicion;
                p.medicamento = d.medicamento;
            }
        }
    }

    // 3. GENERAR EL HTML
    std::ofstream file("Reporte_Pacientes.html");
    if (!file.is_open()) {
        qDebug() << "ERROR: No se pudo abrir el archivo para escribir.";
        return;
    }

    file << "<html><head><meta charset='UTF-8'><title>Historial de Pacientes</title>";
    file << "<style>table {border-collapse: collapse; width: 100%; font-family: Arial;} ";
    file << "th, td {border: 1px solid #ddd; padding: 12px;} ";
    file << "th {background-color: #4CAF50; color: white;}</style></head><body>";
    file << "<h1>Reporte 1 - Historial de Pacientes</h1>";
    file << "<table><tr><th>Paciente</th><th>Edad</th><th>Sangre</th><th>Diagnostico</th><th>Medicamento</th></tr>";

    for (const auto& p : listaPacientes) {
        file << "<tr><td>" << p.nombre << "</td><td>" << p.edad << "</td><td>"
             << p.sangre << "</td><td>" << p.diagnostico << "</td><td>" << p.medicamento << "</td></tr>";
    }

    file << "</table></body></html>";
    file.close();

    qDebug() << "EXITO: El archivo Reporte_Pacientes.html ha sido escrito."; // Mensaje de control 3
}

void ReportGenerator::generateMedicoReport(const std::vector<Token>& tokens) {
    std::vector<Medico> listaMedicos;
    std::vector<Cita> listaCitas;

    // 1. Extraer Médicos y Citas para cruzar datos
    for (size_t i = 0; i < tokens.size(); ++i) {

        // Bloque Médico
        if (tokens[i].lexeme == "medico") {
            Medico m;
            if (i + 2 < tokens.size()) {
                m.nombre = tokens[i+2].lexeme;
                // Quitamos las comillas para evitar fallos de comparación
                m.nombre.erase(std::remove(m.nombre.begin(), m.nombre.end(), '"'), m.nombre.end());
            }

            for (size_t j = i; j < i + 15 && j < tokens.size(); ++j) {
                // Validamos especialidad protegiendo contra errores
                if (tokens[j].lexeme == "especialidad" && j + 2 < tokens.size()) {
                    if (tokens[j+2].type != TokenType::SYMBOL) m.especialidad = tokens[j+2].lexeme;
                    else m.especialidad = "N/A (Error)";
                }
                // Validamos código protegiendo contra errores
                if (tokens[j].lexeme == "codigo" && j + 2 < tokens.size()) {
                    if (tokens[j+2].type != TokenType::SYMBOL) m.codigo = tokens[j+2].lexeme;
                    else m.codigo = "N/A (Error)";


                    m.codigo.erase(std::remove(m.codigo.begin(), m.codigo.end(), '"'), m.codigo.end());
                }
            }
            listaMedicos.push_back(m);
        }

        // Bloque Citas
        if (tokens[i].lexeme == "cita") {
            Cita c;
            if (i + 4 < tokens.size()) {
                c.medico = tokens[i+4].lexeme;
                // LIMPIEZA: Quitamos las comillas del nombre del médico en la cita
                c.medico.erase(std::remove(c.medico.begin(), c.medico.end(), '"'), c.medico.end());
            }
            listaCitas.push_back(c);
        }
    }

    // 2. Conteo de citas por médico
    for (auto& m : listaMedicos) {
        for (const auto& c : listaCitas) {
            // Como ambos nombres ya no tienen comillas, la comparación será exacta
            if (m.nombre == c.medico) {
                m.citasContadas++;
            }
        }
    }

    // 3. Crear HTML original
    std::ofstream file("Reporte_Medicos.html");
    file << "<html><head><meta charset='UTF-8'><style>table {border-collapse: collapse; width: 100%; font-family: Arial;} th, td {border: 1px solid #ddd; padding: 12px;} th {background-color: #2196F3; color: white;}</style></head><body>";
    file << "<h1>Reporte 2 - Carga de Médicos por Especialidad</h1>";
    file << "<table><tr><th>Médico</th><th>Código</th><th>Especialidad</th><th>Citas Programadas</th></tr>";

    for (const auto& m : listaMedicos) {
        file << "<tr><td>" << m.nombre << "</td><td>" << m.codigo << "</td><td>" << m.especialidad << "</td><td>" << m.citasContadas << "</td></tr>";
    }
    file << "</table></body></html>";
    file.close();
}

void ReportGenerator::generateCitaReport(const std::vector<Token>& tokens) {
    std::vector<Cita> listaCitas;

    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].lexeme == "cita") {
            Cita c;
            if (i + 2 < tokens.size()) c.paciente = tokens[i+2].lexeme;
            if (i + 4 < tokens.size()) c.medico = tokens[i+4].lexeme;
            for (size_t j = i; j < i + 20 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "fecha") c.fecha = tokens[j+2].lexeme;
                if (tokens[j].lexeme == "hora") c.hora = tokens[j+2].lexeme;
            }
            listaCitas.push_back(c);
        }
    }

    // Crear HTML
    std::ofstream file("Reporte_Citas.html");
    file << "<html><head><meta charset='UTF-8'><style>table {border-collapse: collapse; width: 100%; font-family: Arial;} th, td {border: 1px solid #ddd; padding: 12px;} th {background-color: #FF9800; color: white;}</style></head><body>";
    file << "<h1>Reporte 3 - Agenda de Citas</h1>";
    file << "<table><tr><th>Fecha</th><th>Hora</th><th>Paciente</th><th>Médico</th></tr>";

    for (const auto& c : listaCitas) {
        file << "<tr><td>" << c.fecha << "</td><td>" << c.hora << "</td><td>" << c.paciente << "</td><td>" << c.medico << "</td></tr>";
    }
    file << "</table></body></html>";
    file.close();
}
void ReportGenerator::generateStatsReport(const std::vector<Token>& tokens) {
    std::string nombreHospital = "Hospital San Carlos";

    // Estructuras de apoyo
    struct MedicoData { std::string nombre; std::string especialidad; };
    struct CitaData { std::string fecha; std::string hora; std::string medico; std::string paciente; };

    std::vector<std::string> listaPacientes;
    std::vector<MedicoData> listaMedicos;
    std::vector<CitaData> listaCitas;
    std::map<std::string, int> conteoMedicamentos;
    std::set<std::string> pacientesConDiag;
    double sumaEdades = 0;

    // 1. RECOLECCIÓN DE DATOS
    for (size_t i = 0; i < tokens.size(); ++i) {

        // DETECTAR NOMBRE DEL HOSPITAL
        if (tokens[i].lexeme == "HOSPITAL") {
            // Si el siguiente token NO es la llave '{', se asume que es el nombre del hospital
            if (i + 1 < tokens.size() && tokens[i+1].lexeme != "{") {
                nombreHospital = tokens[i+1].lexeme;
                // Limpiamos comillas por si el autómata las dejó
                nombreHospital.erase(std::remove(nombreHospital.begin(), nombreHospital.end(), '"'), nombreHospital.end());
            }
        }

        if (tokens[i].lexeme == "paciente") {
            if (i + 2 < tokens.size()) listaPacientes.push_back(tokens[i+2].lexeme);
            for (size_t j = i; j < i + 15 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "edad" && j + 2 < tokens.size()) sumaEdades += std::stoi(tokens[j+2].lexeme);
            }
        }
        if (tokens[i].lexeme == "medico") {
            MedicoData m;
            if (i + 2 < tokens.size()) m.nombre = tokens[i+2].lexeme;
            for (size_t j = i; j < i + 15 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "especialidad" && j + 2 < tokens.size()) m.especialidad = tokens[j+2].lexeme;
            }
            listaMedicos.push_back(m);
        }
        if (tokens[i].lexeme == "cita") {
            CitaData c;
            if (i + 2 < tokens.size()) c.paciente = tokens[i+2].lexeme;
            if (i + 4 < tokens.size()) c.medico = tokens[i+4].lexeme;
            for (size_t j = i; j < i + 20 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "fecha" && j + 2 < tokens.size()) c.fecha = tokens[j+2].lexeme;
                if (tokens[j].lexeme == "hora" && j + 2 < tokens.size()) c.hora = tokens[j+2].lexeme;
            }
            listaCitas.push_back(c);
        }
        if (tokens[i].lexeme == "diagnostico") {
            if (i + 2 < tokens.size()) pacientesConDiag.insert(tokens[i+2].lexeme);
            for (size_t j = i; j < i + 40 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "medicamento" && j + 2 < tokens.size()) conteoMedicamentos[tokens[j+2].lexeme]++;
            }
        }
    }

    // 2. CÁLCULOS
    int totalPacientes = listaPacientes.size();
    int totalMedicos = listaMedicos.size();
    int totalCitas = listaCitas.size();
    double promedioEdad = (totalPacientes > 0) ? (sumaEdades / totalPacientes) : 0.0;

    std::set<size_t> indicesConflicto;
    for (size_t i = 0; i < listaCitas.size(); ++i) {
        for (size_t j = i + 1; j < listaCitas.size(); ++j) {
            if (listaCitas[i].medico == listaCitas[j].medico && listaCitas[i].fecha == listaCitas[j].fecha && listaCitas[i].hora == listaCitas[j].hora) {
                indicesConflicto.insert(i);
                indicesConflicto.insert(j);
            }
        }
    }
    int citasConConflicto = indicesConflicto.size();

    std::string medMasPrescrito = "N/A";
    int maxMed = 0;
    for (auto const& [med, count] : conteoMedicamentos) {
        if (count > maxMed) { maxMed = count; medMasPrescrito = med; }
    }
    if (maxMed > 0) medMasPrescrito += " (" + std::to_string(maxMed) + ")";

    int pctDiag = (totalPacientes > 0) ? (pacientesConDiag.size() * 100 / totalPacientes) : 0;
    std::string diagText = std::to_string(pacientesConDiag.size()) + " de " + std::to_string(totalPacientes) + " (" + std::to_string(pctDiag) + "%)";

    struct EspStats { int medicos=0; int citas=0; std::set<std::string> pacientesUnicos; };
    std::map<std::string, EspStats> statsEsp;
    std::map<std::string, int> citasPorMedico;

    for (const auto& m : listaMedicos) statsEsp[m.especialidad].medicos++;
    for (const auto& c : listaCitas) {
        citasPorMedico[c.medico]++;
        std::string esp = "Desconocida";
        for (const auto& m : listaMedicos) { if (m.nombre == c.medico) { esp = m.especialidad; break; } }
        statsEsp[esp].citas++;
        statsEsp[esp].pacientesUnicos.insert(c.paciente);
    }

    std::string espMasCitas = "N/A";
    int maxCitasEsp = 0;
    std::string docMasCitas = "";
    for (auto const& [esp, data] : statsEsp) {
        if (data.citas > maxCitasEsp) { maxCitasEsp = data.citas; espMasCitas = esp; }
    }
    int maxDocCitas = 0;
    for (const auto& m : listaMedicos) {
        if (m.especialidad == espMasCitas && citasPorMedico[m.nombre] > maxDocCitas) {
            maxDocCitas = citasPorMedico[m.nombre];
            docMasCitas = m.nombre;
        }
    }
    std::string especialidadTopText = espMasCitas;
    if (!docMasCitas.empty()) especialidadTopText += " - " + docMasCitas;

    // 3. GENERACIÓN DEL HTML
    std::ofstream file("Reporte_Estadistico.html");

    file << "<html><head><meta charset='UTF-8'><title>Estadisticas</title>";
    file << "<style>";
    file << "body { font-family: Arial, sans-serif; padding: 20px; background-color: #f9f9f9; }";
    file << "h1 { color: #333; text-align: center; margin-bottom: 5px; }";
    file << "h2 { color: #4CAF50; border-bottom: 2px solid #4CAF50; padding-bottom: 5px; margin-top: 25px; }";
    file << "table { border-collapse: collapse; width: 100%; margin-bottom: 20px; background-color: white; border: 2px solid #000; }";
    file << "th, td { border: 1px solid #000; padding: 10px; text-align: left; }";
    file << "th { background-color: #4CAF50; color: white; }";
    file << ".barra-fondo { width: 100%; background-color: #ddd; border: 1px solid #888; margin-bottom: 5px; }";
    file << ".barra-relleno { height: 18px; background-color: #4CAF50; }";
    file << ".hospital-header { background-color: #e8f5e9; border-left: 5px solid #4CAF50; padding: 12px; font-size: 18px; margin-bottom: 25px; color: #333; }";
    file << "</style></head><body>";

    file << "<h1>REPORTE 4 - ESTADISTICO GENERAL</h1>";

    // Recuadro que destaca el nombre del Hospital
    file << "<div class='hospital-header'><b>Nombre del Hospital:</b> " << nombreHospital << "</div>";

    file << "<h2>Sección A - Indicadores Clave</h2>";
    file << "<table>";
    file << "<tr><th>Indicador</th><th>Valor</th></tr>";
    file << "<tr><td>Total de pacientes</td><td>" << totalPacientes << "</td></tr>";
    file << "<tr><td>Total de médicos</td><td>" << totalMedicos << "</td></tr>";
    file << "<tr><td>Total de citas</td><td>" << totalCitas << "</td></tr>";
    file << "<tr><td>Citas con conflicto</td><td>" << citasConConflicto << "</td></tr>";
    file << "<tr><td>Pacientes con diagnóstico</td><td>" << diagText << "</td></tr>";
    file << "<tr><td>Medicamento más prescrito</td><td>" << medMasPrescrito << "</td></tr>";
    file << "<tr><td>Especialidad con más citas</td><td>" << especialidadTopText << "</td></tr>";
    file << "<tr><td>Promedio de edad</td><td>" << promedioEdad << " años</td></tr>";
    file << "</table>";

    file << "<h2>Sección B - Distribución por Especialidad</h2>";
    file << "<table>";
    file << "<tr><th>Especialidad</th><th>Médicos</th><th>Citas</th><th>Pacientes</th><th>Ocupación</th></tr>";

    for (auto const& [key, val] : statsEsp) {
        int ocupacion = (totalCitas > 0) ? (val.citas * 100 / totalCitas) : 0;
        file << "<tr>";
        file << "<td>" << key << "</td>";
        file << "<td>" << val.medicos << "</td>";
        file << "<td>" << val.citas << "</td>";
        file << "<td>" << val.pacientesUnicos.size() << "</td>";
        file << "<td><div class='barra-fondo'><div class='barra-relleno' style='width:" << ocupacion << "%;'></div></div>" << ocupacion << "%</td>";
        file << "</tr>";
    }

    file << "</table>";
    file << "</body></html>";
    file.close();
}

void ReportGenerator::generateErrorReport(const LexicalAnalyzer& lexer) {
    std::ofstream file("Reporte_Errores.html");

    file << "<html><head><meta charset='UTF-8'><title>Tabla de Errores Léxicos</title>";
    file << "<style>";
    file << "body { font-family: Arial, sans-serif; padding: 20px; background-color: #f9f9f9; }";
    file << "h1 { color: #333; text-align: center; margin-bottom: 20px; }";
    file << "table { border-collapse: collapse; width: 100%; margin-bottom: 30px; background-color: white; border: 2px solid #000; }";
    file << "th, td { border: 1px solid #000; padding: 10px; text-align: left; }";
    file << "th { background-color: #4CAF50; color: white; }";
    file << "</style></head><body>";

    file << "<h1>REPORTE DE ERRORES LÉXICOS</h1>";

    if (lexer.errors.empty()) {
        file << "<h3 style='color: #4CAF50; text-align: center;'>Análisis exitoso: No se encontraron errores léxicos en el archivo.</h3>";
    } else {
        file << "<table>";
        file << "<tr><th>No.</th><th>Lexema</th><th>Tipo de Error</th><th>Descripción</th><th>Línea</th><th>Columna</th></tr>";

        int contador = 1;
        for (const auto& err : lexer.errors) {
            file << "<tr>";
            file << "<td>" << contador++ << "</td>";
            file << "<td>" << err.lexeme << "</td>";
            file << "<td>" << err.type << "</td>";
            file << "<td>" << err.description << "</td>";
            file << "<td>" << err.line << "</td>";
            file << "<td>" << err.column << "</td>";
            file << "</tr>";
        }
        file << "</table>";
    }

    file << "</body></html>";
    file.close();
}

void ReportGenerator::generateGraphviz(const std::vector<Token>& tokens) {
    std::string nombreHospital = "Hospital San Carlos";

    struct PacienteGraph { std::string id; std::string nombre; std::string info; };
    struct MedicoGraph { std::string id; std::string nombre; std::string info; };
    struct CitaGraph { std::string pacNombre; std::string medNombre; std::string fechaHora; };
    struct DiagGraph { std::string id; std::string pacNombre; std::string condicion; };

    std::vector<PacienteGraph> pacientes;
    std::vector<MedicoGraph> medicos;
    std::vector<CitaGraph> citas;
    std::vector<DiagGraph> diagnosticos;

    int pCont = 0, mCont = 0, dCont = 0;

    // 1. Extraer los datos y asignarles IDs seguros (p0,..)
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].lexeme == "HOSPITAL" && i + 1 < tokens.size() && tokens[i+1].lexeme != "{") {
            nombreHospital = tokens[i+1].lexeme;
            nombreHospital.erase(std::remove(nombreHospital.begin(), nombreHospital.end(), '"'), nombreHospital.end());
        }

        if (tokens[i].lexeme == "paciente") {
            PacienteGraph p;
            p.id = "p" + std::to_string(pCont++);
            if (i + 2 < tokens.size()) p.nombre = tokens[i+2].lexeme;
            p.nombre.erase(std::remove(p.nombre.begin(), p.nombre.end(), '"'), p.nombre.end());

            std::string sangre = "";
            for (size_t j = i; j < i + 40 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "tipo_sangre" && j + 2 < tokens.size()) sangre = tokens[j+2].lexeme;
            }
            sangre.erase(std::remove(sangre.begin(), sangre.end(), '"'), sangre.end());
            p.info = p.nombre + "\\nSangre: " + sangre;
            pacientes.push_back(p);
        }

        if (tokens[i].lexeme == "medico") {
            MedicoGraph m;
            m.id = "m" + std::to_string(mCont++);
            if (i + 2 < tokens.size()) m.nombre = tokens[i+2].lexeme;
            m.nombre.erase(std::remove(m.nombre.begin(), m.nombre.end(), '"'), m.nombre.end());

            std::string esp = "";
            for (size_t j = i; j < i + 15 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "especialidad" && j + 2 < tokens.size()) esp = tokens[j+2].lexeme;
            }
            m.info = m.nombre + "\\n" + esp;
            medicos.push_back(m);
        }

        if (tokens[i].lexeme == "cita") {
            CitaGraph c;
            if (i + 2 < tokens.size()) c.pacNombre = tokens[i+2].lexeme;
            if (i + 4 < tokens.size()) c.medNombre = tokens[i+4].lexeme;
            c.pacNombre.erase(std::remove(c.pacNombre.begin(), c.pacNombre.end(), '"'), c.pacNombre.end());
            c.medNombre.erase(std::remove(c.medNombre.begin(), c.medNombre.end(), '"'), c.medNombre.end());

            std::string f = "", h = "";
            for (size_t j = i; j < i + 40 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "fecha" && j + 2 < tokens.size()) f = tokens[j+2].lexeme;
                if (tokens[j].lexeme == "hora" && j + 2 < tokens.size()) h = tokens[j+2].lexeme;
            }
            c.fechaHora = f + " " + h;
            citas.push_back(c);
        }

        if (tokens[i].lexeme == "diagnostico") {
            DiagGraph d;
            d.id = "d" + std::to_string(dCont++);
            if (i + 2 < tokens.size()) d.pacNombre = tokens[i+2].lexeme;
            d.pacNombre.erase(std::remove(d.pacNombre.begin(), d.pacNombre.end(), '"'), d.pacNombre.end());

            for (size_t j = i; j < i + 20 && j < tokens.size(); ++j) {
                if (tokens[j].lexeme == "condicion" && j + 2 < tokens.size()) {
                    d.condicion = tokens[j+2].lexeme;
                    d.condicion.erase(std::remove(d.condicion.begin(), d.condicion.end(), '"'), d.condicion.end());
                }
            }
            diagnosticos.push_back(d);
        }
    }

    // 2. Generar el archivo .dot
    std::ofstream file("hospital.dot");
    if (!file.is_open()) return;

    file << "digraph Hospital {\n";
    file << "    rankdir=TB;\n";
    file << "    node [shape=box, style=filled, fontname=\"Arial\"];\n\n";

    // Nodos principales (Raíz y Secciones)
    file << "    H [label=\"" << nombreHospital << "\", fillcolor=\"#1A4731\", fontcolor=white, shape=ellipse];\n";
    file << "    SEC_P [label=\"PACIENTES\", fillcolor=\"#4CAF50\", fontcolor=white];\n";
    file << "    SEC_M [label=\"MEDICOS\", fillcolor=\"#4CAF50\", fontcolor=white];\n";
    file << "    SEC_C [label=\"CITAS\", fillcolor=\"#4CAF50\", fontcolor=white];\n";
    file << "    SEC_D [label=\"DIAGNOSTICOS\", fillcolor=\"#4CAF50\", fontcolor=white];\n\n";

    file << "    H -> SEC_P; H -> SEC_M; H -> SEC_C; H -> SEC_D;\n\n";

    // Nodos de Pacientes
    for (const auto& p : pacientes) {
        file << "    " << p.id << " [label=\"" << p.info << "\", fillcolor=\"#D4EDDA\"];\n";
        file << "    SEC_P -> " << p.id << ";\n";
    }

    // Nodos de Médicos
    for (const auto& m : medicos) {
        file << "    " << m.id << " [label=\"" << m.info << "\", fillcolor=\"#D6EAF8\"];\n";
        file << "    SEC_M -> " << m.id << ";\n";
    }

    // Nodos de Diagnósticos y conexión con Pacientes
    for (const auto& d : diagnosticos) {
        file << "    " << d.id << " [label=\"" << d.condicion << "\", fillcolor=\"#FDEBD0\", style=dashed];\n";
        file << "    SEC_D -> " << d.id << ";\n";
        // Buscar el ID del paciente para conectarlo
        for (const auto& p : pacientes) {
            if (p.nombre == d.pacNombre) {
                file << "    " << d.id << " -> " << p.id << " [color=\"#E67E22\", label=\"diagnosticado\"];\n";
            }
        }
    }

    // Relaciones de Citas (Flechas entre pacientes y médicos)
    file << "\n    // Relaciones de Citas\n";
    for (const auto& c : citas) {
        std::string idP = "", idM = "";
        for (const auto& p : pacientes) { if (p.nombre == c.pacNombre) idP = p.id; }
        for (const auto& m : medicos) { if (m.nombre == c.medNombre) idM = m.id; }

        if (!idP.empty() && !idM.empty()) {
            file << "    " << idP << " -> " << idM << " [label=\"" << c.fechaHora << "\", color=\"#2E86C1\"];\n";
        }
    }

    file << "}\n";
    file.close();
    system("dot -Tpng hospital.dot -o hospital.png");
}