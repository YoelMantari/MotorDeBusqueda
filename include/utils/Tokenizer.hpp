#ifndef TOKENIZER_HPP
#define TOKENIZER_HPP

#include <vector>
#include <string>

class Tokenizer {
public:
    // Convierte texto crudo en una lista de tokens normalizados
    static std::vector<std::string> tokenize(const std::string& text);
};

#endif