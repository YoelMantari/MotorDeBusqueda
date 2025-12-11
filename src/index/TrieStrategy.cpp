#include "../../include/index/TrieStrategy.hpp"
#include <algorithm>

TrieStrategy::TrieStrategy() {
    root = new TrieNode(); // Nodo raiz vacio
    vocabSize = 0;
    memoryTracker = sizeof(TrieStrategy) + sizeof(TrieNode);
}

TrieStrategy::~TrieStrategy() {
    delete root;
}

void TrieStrategy::insert(const std::string& term, int docId) {
    if (term.empty()) return;

    TrieNode* current = root;
    std::string word = term;

    while (!word.empty()) {
        char firstChar = word[0];
        
        // Caso 1: No existe arista con el primer caracter
        if (current->children.find(firstChar) == current->children.end()) {
            TrieNode* newNode = new TrieNode(word);
            newNode->isEndOfWord = true;
            newNode->postings = new InvertedList();
            newNode->postings->push_back({docId, 1});
            
            current->children[firstChar] = newNode;
            vocabSize++;
            
            memoryTracker += sizeof(TrieNode) + newNode->text.capacity();
            return;
        }

        // Caso 2: Existe arista, comparar prefijos
        TrieNode* child = current->children[firstChar];
        std::string label = child->text;
        
        // Encontrar longitud del prefijo comun
        size_t j = 0;
        while (j < label.length() && j < word.length() && label[j] == word[j]) {
            j++;
        }

        // Caso 2a: Split necesario (el prefijo comun es menor que la etiqueta del nodo)
        if (j < label.length()) {
            // Crear nodo intermedio con la parte comun
            TrieNode* splitNode = new TrieNode(label.substr(0, j));
            
            memoryTracker += sizeof(TrieNode) + splitNode->text.capacity();
            
            // Ajustar el nodo hijo existente (ahora sera hijo del splitNode)
            child->text = label.substr(j); // Resto de la etiqueta original
            splitNode->children[child->text[0]] = child;
            
            // Reemplazar el hijo en el nodo actual
            current->children[firstChar] = splitNode;
            
            // Ahora insertamos el resto de la palabra en el splitNode
            if (j == word.length()) {
                // La palabra termino en el splitNode
                splitNode->isEndOfWord = true;
                splitNode->postings = new InvertedList();
                splitNode->postings->push_back({docId, 1});
                vocabSize++;
            } else {
                // Crear nuevo nodo para el resto de la palabra
                std::string restWord = word.substr(j);
                TrieNode* newLeaf = new TrieNode(restWord);
                newLeaf->isEndOfWord = true;
                newLeaf->postings = new InvertedList();
                newLeaf->postings->push_back({docId, 1});
                
                splitNode->children[restWord[0]] = newLeaf;
                vocabSize++;
                
                memoryTracker += sizeof(TrieNode) + newLeaf->text.capacity();
            }
            return;
        }

        // Caso 2b: La etiqueta completa es prefijo de la palabra (j == label.length())
        // Avanzamos al siguiente nodo
        current = child;
        word = word.substr(j);
    }

    // Si llegamos aqui, la palabra termino exactamente en un nodo existente
    if (!current->isEndOfWord) {
        current->isEndOfWord = true;
        current->postings = new InvertedList();
        vocabSize++;
    }
    
    // Actualizar postings
    InvertedList& list = *(current->postings);
    if (!list.empty() && list.back().docId == docId) {
        list.back().freq++;
    } else {
        list.push_back({docId, 1});
    }
}

InvertedList* TrieStrategy::getPostings(const std::string& term) {
    TrieNode* current = root;
    std::string word = term;

    while (!word.empty()) {
        char firstChar = word[0];
        if (current->children.find(firstChar) == current->children.end()) {
            return nullptr;
        }

        TrieNode* child = current->children[firstChar];
        std::string label = child->text;

        // Verificar si la etiqueta coincide con el prefijo de la palabra buscada
        if (word.length() < label.length()) {
            // La palabra es mas corta que la etiqueta -> no existe
            return nullptr;
        }

        if (word.substr(0, label.length()) != label) {
            // No coinciden los caracteres
            return nullptr;
        }

        // Avanzar
        word = word.substr(label.length());
        current = child;
    }

    if (current->isEndOfWord) return current->postings;
    return nullptr;
}

size_t TrieStrategy::getVocabularySize() const {
    return vocabSize;
}

void TrieStrategy::clear() {
    delete root;
    root = new TrieNode();
    vocabSize = 0;
    memoryTracker = sizeof(TrieStrategy) + sizeof(TrieNode);
}

long long TrieStrategy::getMemoryUsage() const {
    return memoryTracker;
}
