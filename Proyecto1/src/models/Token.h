#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// Tipos de tokens permitidos en el lenguaje
enum class TokenType {
    RESERVED, ESPECIALIDAD, DOSIS, SYMBOL, INTEGER,
    STRING, DATE, TIME, SANGRE, ID_CODE, UNKNOWN
};

class Token {
public:
    TokenType type;
    std::string lexeme;
    int line;
    int column;

    Token(TokenType type, std::string lexeme, int line, int column);
    std::string getTypeString() const;
};

class LexicalError {
public:
    std::string lexeme;
    std::string type;
    std::string description;
    int line;
    int column;

    LexicalError(std::string lexeme, std::string type, std::string description, int line, int column);
};

#endif // TOKEN_H