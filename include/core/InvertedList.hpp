#ifndef INVERTEDLIST_HPP
#define INVERTEDLIST_HPP

#include <vector>
#include <cstdint>

// Representa la aparición de un término en un documento
struct Posting {
    int docId;
    int freq;
};

// Definición de la Lista Invertida
using InvertedList = std::vector<Posting>;

#endif