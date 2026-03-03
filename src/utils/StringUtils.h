#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>
#include <sstream>

namespace StringUtils {
    // Función exigida para separar los datos por comas
    inline std::vector<std::string> split(const std::string& linea, char delim) {
        std::vector<std::string> tokens;
        std::stringstream ss(linea);
        std::string token;
        while (std::getline(ss, token, delim)) {
            tokens.push_back(token);
        }
        return tokens;
    }

    // Funciones extra para limpiar espacios y convertir textos a números de forma segura
    inline std::string trim(const std::string& s) {
        size_t inicio = s.find_first_not_of(" \t\r\n");
        if (inicio == std::string::npos) return "";
        size_t fin = s.find_last_not_of(" \t\r\n");
        return s.substr(inicio, fin - inicio + 1);
    }

    inline int toInt(const std::string& s) {
        try { return std::stoi(trim(s)); } 
        catch (...) { return -1; }
    }

    inline double toDouble(const std::string& s) {
        try { return std::stod(trim(s)); } 
        catch (...) { return -1.0; }
    }
}
#endif