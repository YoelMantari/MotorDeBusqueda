#ifndef SEARCHENGINE_HPP
#define SEARCHENGINE_HPP

#include <string>
#include <vector>
#include <map>
#include <memory>
#include "../index/IndexStrategy.hpp"

class SearchEngine {
private:
    IndexStrategy* indexStrategy; // Puntero raw para manejo manual en CLI
    int totalDocs;
    std::map<int, std::string> docContentDB; // Mini base de datos en memoria

public:
    SearchEngine(IndexStrategy* strategy);
    ~SearchEngine();

    void addDocument(int id, const std::string& content);
    void search(const std::string& query);
    
    // Métodos de gestión
    void setStrategy(IndexStrategy* strategy);
    IndexStrategy* getStrategy();
    void clearIndex();
    void printStats();
};

#endif