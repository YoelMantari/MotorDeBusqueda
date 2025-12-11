#include "../../include/ui/CLI.hpp"
#include "../../include/index/HashStrategy.hpp"
#include "../../include/index/TrieStrategy.hpp"
#include "../../include/utils/DataLoader.hpp"
#include <iostream>
#include <string>
#include <chrono> // Para medir el tiempo (requisito de Tesis)

CLI::CLI() : isRunning(true) {
    // Inicia por defecto con Hashing
    engine = std::make_unique<SearchEngine>(new HashStrategy());
}

void CLI::run() {
    std::cout << "========================================" << std::endl;
    std::cout << "   MOTOR DE BUSQUEDA - TESIS 1 (UNI)    " << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Carga inicial de datos simulada
    loadDataset();

    while (isRunning) {
        printMenu();
        handleInput();
    }
}

void CLI::printMenu() {
    std::cout << "\n--- MENU PRINCIPAL ---" << std::endl;
    std::cout << "[1] Buscar" << std::endl;
    std::cout << "[2] Cambiar Estrategia (Actual: " 
              << (dynamic_cast<HashStrategy*>(engine->getStrategy()) ? "HASH" : "TRIE") 
              << ")" << std::endl;
    std::cout << "[3] Ver Estadisticas de Memoria/Indice" << std::endl;
    std::cout << "[0] Salir" << std::endl;
    std::cout << "Seleccione una opcion: ";
}

void CLI::handleInput() {
    int option;
    if (!(std::cin >> option)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return;
    }
    std::cin.ignore(); // Limpiar buffer

    switch (option) {
        case 1: executeSearch(); break;
        case 2: switchStrategy(); break;
        case 3: engine->printStats(); break;
        case 0: isRunning = false; break;
        default: std::cout << "Opcion invalida." << std::endl;
    }
}

void CLI::switchStrategy() {
    std::cout << "\nCambiando estructura de indice..." << std::endl;
    // Aquí implementas la lógica para borrar el índice actual y crear el otro
    // Para el prototipo, simplemente alternamos:
    if (dynamic_cast<HashStrategy*>(engine->getStrategy())) {
        engine->setStrategy(new TrieStrategy());
        std::cout << ">> Estrategia cambiada a: TRIE (Arbol de Prefijos)" << std::endl;
    } else {
        engine->setStrategy(new HashStrategy());
        std::cout << ">> Estrategia cambiada a: HASH (Tabla Hash)" << std::endl;
    }
    // IMPORTANTE: Al cambiar estrategia, hay que re-indexar los datos
    loadDataset(); 
}

void CLI::loadDataset() {
    std::cout << "Indexando documentos... ";
    auto start = std::chrono::high_resolution_clock::now();
    
    engine->clearIndex();
    
    // Carga de NFCorpus
    // Asumimos que la carpeta nfcorpus_data esta en la raiz del proyecto
    DataLoader::loadNFCorpus("nfcorpus_data", *engine);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Completado en " << duration.count() << " us." << std::endl;
}

void CLI::executeSearch() {
    std::cout << "\nIngrese su consulta: ";
    std::string query;
    std::getline(std::cin, query);

    auto start = std::chrono::high_resolution_clock::now();
    engine->search(query);
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "[METRICA] Tiempo de respuesta: " << duration.count() << " us." << std::endl;
}