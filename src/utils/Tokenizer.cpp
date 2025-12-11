#include "../../include/utils/Tokenizer.hpp"
#include <algorithm>
#include <cctype>

std::vector<std::string> Tokenizer::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::string temp;
    
    for (char c : text) {
        if (std::isalpha(c)) {
            temp += std::tolower(c);
        } else if (!temp.empty()) {
            tokens.push_back(temp);
            temp = "";
        }
    }
    if (!temp.empty()) tokens.push_back(temp);
    
    return tokens;
}