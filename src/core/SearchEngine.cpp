#include "../../include/core/SearchEngine.hpp"
#include "../../include/utils/Tokenizer.hpp"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>

SearchEngine::SearchEngine(IndexStrategy* strategy) : indexStrategy(strategy), totalDocs(0) {}

SearchEngine::~SearchEngine() {
    if (indexStrategy) delete indexStrategy;
}

void SearchEngine::addDocument(int id, const std::string& content) {
    docContentDB[id] = content;
    totalDocs++;
    auto tokens = Tokenizer::tokenize(content);
    for (const auto& token : tokens) {
        indexStrategy->insert(token, id);
    }
}

void SearchEngine::search(const std::string& query) {
    auto queryTokens = Tokenizer::tokenize(query);
    std::map<int, double> scores;

    std::cout << "[INFO] Procesando consulta..." << std::endl;

    for (const auto& term : queryTokens) {
        InvertedList* postings = indexStrategy->getPostings(term);
        if (postings) {
            int df = postings->size();
            double idf = std::log10((double)totalDocs / (df + 1)); // +1 para evitar div/0

            for (const auto& p : *postings) {
                double tf = 1.0 + std::log10((double)p.freq);
                scores[p.docId] += tf * idf;
            }
        }
    }

    // Ordenamiento
    std::vector<std::pair<int, double>> results(scores.begin(), scores.end());
    std::sort(results.begin(), results.end(), 
        [](const auto& a, const auto& b) { return a.second > b.second; });

    // Mostrar Top 5
    int count = 0;
    std::cout << "\n--- Resultados Top 5 ---" << std::endl;
    for (const auto& res : results) {
        if (count++ >= 5) break;
        std::string snippet = docContentDB[res.first];
        if (snippet.length() > 50) snippet = snippet.substr(0, 50) + "...";
        
        std::cout << "DocID: " << res.first 
                  << " | Score: " << res.second 
                  << " | " << snippet << std::endl;
    }
    if (results.empty()) std::cout << "No se encontraron resultados." << std::endl;
}

void SearchEngine::setStrategy(IndexStrategy* strategy) {
    if (indexStrategy) delete indexStrategy;
    indexStrategy = strategy;
    totalDocs = 0; // Reiniciar contador porque se borró el índice
    docContentDB.clear(); 
}

IndexStrategy* SearchEngine::getStrategy() {
    return indexStrategy;
}

void SearchEngine::clearIndex() {
    indexStrategy->clear();
    totalDocs = 0;
    docContentDB.clear();
}

void SearchEngine::printStats() {
    std::cout << "[ESTADISTICAS] Vocabulario: " << indexStrategy->getVocabularySize() 
              << " terminos unicos." << std::endl;
    std::cout << "[ESTADISTICAS] Total Documentos: " << totalDocs << std::endl;
    
    long long memBytes = indexStrategy->getMemoryUsage();
    double memMB = memBytes / (1024.0 * 1024.0);
    
    std::cout << "[METRICA] Memoria Estructural del Indice: " 
              << memBytes << " Bytes (" 
              << std::fixed << std::setprecision(2) << memMB << " MB)" << std::endl;
}