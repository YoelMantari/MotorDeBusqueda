#ifndef TRIENODE_HPP
#define TRIENODE_HPP

#include "../core/InvertedList.hpp"
#include <map>
#include <string>

struct TrieNode {
    std::map<char, TrieNode*> children;
    std::string text; // Fragmento de texto comprimido (arista entrante)
    InvertedList* postings;
    bool isEndOfWord;

    TrieNode(std::string txt = "");
    ~TrieNode();
};

#endif