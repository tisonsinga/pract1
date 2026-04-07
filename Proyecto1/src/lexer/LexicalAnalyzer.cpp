#include "LexicalAnalyzer.h"
#include <cctype>

bool isFechaValida(const std::string& fecha) {
    if (fecha.length() != 10) return false;
    try {
        int anio = std::stoi(fecha.substr(0, 4));
        int mes = std::stoi(fecha.substr(5, 2));
        int dia = std::stoi(fecha.substr(8, 2));

        if (mes < 1 || mes > 12) return false;

        int diasEnMes[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        if (mes == 2 && ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0))) {
            diasEnMes[2] = 29;
        }
        if (dia < 1 || dia > diasEnMes[mes]) return false;
    } catch (...) {
        return false;
    }
    return true;
}

bool isHoraValida(const std::string& hora) {
    if (hora.length() != 5) return false;
    try {
        int h = std::stoi(hora.substr(0, 2));
        int m = std::stoi(hora.substr(3, 2));
        if (h < 0 || h > 23 || m < 0 || m > 59) return false;
    } catch (...) {
        return false;
    }
    return true;
}

LexicalAnalyzer::LexicalAnalyzer(std::string text) {
    input = text;
    pos = 0;
    line = 1;
    column = 1;
}

char LexicalAnalyzer::peek() {
    if ((size_t)pos >= input.length()) return '\0';
    return input[pos];
}

char LexicalAnalyzer::advance() {
    char c = input[pos++];
    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }
    return c;
}

void LexicalAnalyzer::analyze() {
    // lambda para clasificar palabras y evitar errores de declaracion en el .h
    auto classifyWord = [](const std::string& w) -> TokenType {
        if (w == "HOSPITAL" || w == "PACIENTES" || w == "MEDICOS" ||
            w == "CITAS" || w == "DIAGNOSTICOS" || w == "paciente" ||
            w == "medico" || w == "cita" || w == "diagnostico" ||
            w == "con" || w == "edad" || w == "tipo_sangre" ||
            w == "habitacion" || w == "especialidad" || w == "codigo" ||
            w == "fecha" || w == "hora" || w == "condicion" ||
            w == "medicamento" || w == "dosis") {
            return TokenType::RESERVED;
        }
        if (w == "CARDIOLOGIA" || w == "NEUROLOGIA" || w == "PEDIATRIA" ||
            w == "CIRUGIA" || w == "MEDICINA_GENERAL" || w == "ONCOLOGIA") {
            return TokenType::ESPECIALIDAD;
        }
        if (w == "DIARIA" || w == "CADA_8_HORAS" || w == "CADA_12_HORAS" || w == "SEMANAL") {
            return TokenType::DOSIS;
        }
        return TokenType::UNKNOWN;
    };

    int state = 0;
    std::string lexeme = "";

    while (true) {
        char c = peek();

        unsigned char uc = static_cast<unsigned char>(c);

        switch (state) {
        case 0:
            if (isspace(uc) || c == (char)160) { advance(); break; }
            if (c == '\0') return; // fin de archivo

            if (c == '{' || c == '}' || c == '[' || c == ']' || c == ':' || c == ',' || c == ';') {
                lexeme += advance();
                tokens.push_back(Token(TokenType::SYMBOL, lexeme, line, column - 1));
                lexeme = "";
                break;
            }
            if (isalpha(uc) || c == '_') { lexeme += advance(); state = 1; break; }
            if (isdigit(uc)) { lexeme += advance(); state = 2; break; }
            if (c == '"') { lexeme += advance(); state = 3; break; }

            // si no cayo en nada anterior, es un error lexico
            lexeme += advance();
            errors.push_back(LexicalError(lexeme, "Caracter Ilegal", "El caracter no pertenece al lenguaje", line, column - 1));
            lexeme = "";
            break;

        case 1:
            if (isalnum(c) || c == '_') { lexeme += advance(); }
            else if (c == '-' && (lexeme == "MED" || lexeme == "PAC")) { lexeme += advance(); state = 20; }
            else if ((c == '+' || c == '-') && (lexeme == "A" || lexeme == "B" || lexeme == "O" || lexeme == "AB")) {
                lexeme += advance();
                tokens.push_back(Token(TokenType::SANGRE, lexeme, line, column - lexeme.length()));
                lexeme = "";
                state = 0;
            } else {
                TokenType type = classifyWord(lexeme);
                if (type != TokenType::UNKNOWN) { tokens.push_back(Token(type, lexeme, line, column - lexeme.length())); }
                else { errors.push_back(LexicalError(lexeme, "Palabra no reconocida", "La palabra no pertenece al vocabulario", line, column - lexeme.length())); }
                lexeme = "";
                state = 0;
            }
            break;

        case 2:
            if (isdigit(c)) { lexeme += advance(); }
            else if (c == '-' && lexeme.length() == 4) { lexeme += advance(); state = 10; }
            else if (c == ':' && lexeme.length() <= 2) { lexeme += advance(); state = 15; }
            else {
                // es un numero normal
                tokens.push_back(Token(TokenType::INTEGER, lexeme, line, column - lexeme.length()));
                lexeme = "";
                state = 0;
            }
            break;

        case 3: // estado para strings
            if (c == '"') {
                lexeme += advance();
                tokens.push_back(Token(TokenType::STRING, lexeme, line, column - lexeme.length()));
                lexeme = "";
                state = 0;
            } else if (c == '\n' || c == '\0') {
                errors.push_back(LexicalError(lexeme, "Cadena sin cerrar", "Falta la comilla de cierre", line, column - lexeme.length()));
                lexeme = "";
                state = 0;
                if (c == '\n') advance();
            } else { lexeme += advance(); }
            break;

        case 10: // validando formato de fecha
            if (isdigit(c)) { lexeme += advance(); }
            else if (c == '-' && lexeme.length() == 7) { lexeme += advance(); state = 11; }
            else {
                errors.push_back(LexicalError(lexeme, "Fecha Invalida", "Formato esperado: AAAA-MM-DD", line, column - lexeme.length()));
                lexeme = "";
                state = 0;
            }
            break;

        case 11:
            if (isdigit(c)) { lexeme += advance(); }
            else {
                // Valida la fecha antes de guardarla
                if (isFechaValida(lexeme)) {
                    tokens.push_back(Token(TokenType::DATE, lexeme, line, column - lexeme.length()));
                } else {
                    errors.push_back(LexicalError(lexeme, "Fecha fuera de rango", "El mes o dia no es valido. Formato esperado: AAAA-MM-DD", line, column - lexeme.length()));
                }
                lexeme = "";
                state = 0;
            }
            break;

        case 15: // validando hora
            if (isdigit(c)) { lexeme += advance(); }
            else {
                // NUEVO: Validar la hora antes de guardarla
                if (isHoraValida(lexeme)) {
                    tokens.push_back(Token(TokenType::TIME, lexeme, line, column - lexeme.length()));
                } else {
                    errors.push_back(LexicalError(lexeme, "Hora fuera de rango", "La hora no es valida. Formato esperado: HH:MM en 24h", line, column - lexeme.length()));
                }
                lexeme = "";
                state = 0;
            }
            break;
        case 20: // ids de medicos o pacientes
            if (isdigit(c)) { lexeme += advance(); }
            else {
                tokens.push_back(Token(TokenType::ID_CODE, lexeme, line, column - lexeme.length()));
                lexeme = "";
                state = 0;
            }
            break;
        }
    }
}