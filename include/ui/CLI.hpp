#ifndef SEARCH_ENGINE_CLI_HPP
#define SEARCH_ENGINE_CLI_HPP

#include <memory>
#include "../core/SearchEngine.hpp"

class CLI {
private:
    std::unique_ptr<SearchEngine> engine;
    bool isRunning;

    void printMenu();
    void handleInput();
    void switchStrategy(); // Para cambiar entre Trie y Hash
    void loadDataset();    // Simula la carga de Cranfield
    void executeSearch();

public:
    CLI();
    void run();
};

#endif // SEARCH_ENGINE_CLI_HPP