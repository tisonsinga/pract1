#ifndef LEXICALANALYZER_H
#define LEXICALANALYZER_H

#include <string>
#include <vector>
#include "../models/Token.h"

class LexicalAnalyzer {
private:
    std::string input;
    int pos;
    int line;
    int column;

    char peek(); // ver siguiente char
    char advance(); // avanzar en la cadena

public:
    // listas para guardar los resultados del analisis
    std::vector<Token> tokens;
    std::vector<LexicalError> errors;

    LexicalAnalyzer(std::string text);
    void analyze();
};

#endif // LEXICALANALYZER_H