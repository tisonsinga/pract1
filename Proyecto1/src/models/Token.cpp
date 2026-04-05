#include "Token.h"

Token::Token(TokenType type, std::string lexeme, int line, int column) {
    this->type = type;
    this->lexeme = lexeme;
    this->line = line;
    this->column = column;
}

// Metodo para imprimir el tipo de token como texto
std::string Token::getTypeString() const {
    switch (type) {
    case TokenType::RESERVED: return "Reservada";
    case TokenType::ESPECIALIDAD: return "Especialidad";
    case TokenType::DOSIS: return "Dosis";
    case TokenType::SYMBOL: return "Simbolo";
    case TokenType::INTEGER: return "Entero";
    case TokenType::STRING: return "Cadena";
    case TokenType::DATE: return "Fecha";
    case TokenType::TIME: return "Hora";
    case TokenType::SANGRE: return "Tipo Sangre";
    case TokenType::ID_CODE: return "Codigo ID";
    default: return "Desconocido";
    }
}

LexicalError::LexicalError(std::string lexeme, std::string type, std::string description, int line, int column) {
    this->lexeme = lexeme;
    this->type = type;
    this->description = description;
    this->line = line;
    this->column = column;
}