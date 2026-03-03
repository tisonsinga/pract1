#include "FileReader.h"
#include "../utils/StringUtils.h"
#include <fstream>
#include <iostream>

std::vector<Estudiante> FileReader::leerEstudiantes(const std::string& ruta) {
    std::vector<Estudiante> lista;
    std::ifstream archivo(ruta);
    std::string linea;

    if (!archivo.is_open()) {
        std::cout << "Error al abrir: " << ruta << std::endl;
        return lista;
    }

    while (std::getline(archivo, linea)) {
        std::vector<std::string> campos = StringUtils::split(linea, ',');
        if (campos.size() == 5) { // [cite: 2164-2171]
            lista.push_back(Estudiante(
                StringUtils::toInt(campos[0]),
                StringUtils::trim(campos[1]),
                StringUtils::trim(campos[2]),
                StringUtils::trim(campos[3]),
                StringUtils::toInt(campos[4])
            ));
        }
    }
    archivo.close();
    return lista;
}

std::vector<Curso> FileReader::leerCursos(const std::string& ruta) {
    std::vector<Curso> lista;
    std::ifstream archivo(ruta);
    std::string linea;

    if (!archivo.is_open()) return lista;

    while (std::getline(archivo, linea)) {
        std::vector<std::string> campos = StringUtils::split(linea, ',');
        if (campos.size() == 5) { // [cite: 2179-2186]
            lista.push_back(Curso(
                StringUtils::toInt(campos[0]),
                StringUtils::trim(campos[1]),
                StringUtils::toInt(campos[2]),
                StringUtils::toInt(campos[3]),
                StringUtils::trim(campos[4])
            ));
        }
    }
    return lista;
}

std::vector<Nota> FileReader::leerNotas(const std::string& ruta) {
    std::vector<Nota> lista;
    std::ifstream archivo(ruta);
    std::string linea;

    if (!archivo.is_open()) return lista;

    while (std::getline(archivo, linea)) {
        std::vector<std::string> campos = StringUtils::split(linea, ',');
        if (campos.size() == 5) { // [cite: 2193-2200]
            lista.push_back(Nota(
                StringUtils::toInt(campos[0]),
                StringUtils::toInt(campos[1]),
                StringUtils::toDouble(campos[2]),
                StringUtils::trim(campos[3]),
                StringUtils::toInt(campos[4])
            ));
        }
    }
    return lista;
}