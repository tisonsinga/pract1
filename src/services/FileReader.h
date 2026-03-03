#ifndef FILE_READER_H
#define FILE_READER_H

#include <vector>
#include <string>
#include "../models/Estudiante.h"
#include "../models/Curso.h"
#include "../models/Nota.h"

class FileReader {
public:
    static std::vector<Estudiante> leerEstudiantes(const std::string& ruta);
    static std::vector<Curso> leerCursos(const std::string& ruta);
    static std::vector<Nota> leerNotas(const std::string& ruta);
};
#endif