#ifndef DATALOADER_HPP
#define DATALOADER_HPP

#include <string>
#include <vector>
#include "../core/SearchEngine.hpp"

class DataLoader {
public:
    // Carga el archivo cran.all.1400 en el motor
    static void loadCranfield(const std::string& filepath, SearchEngine& engine);

    // Carga el dataset NFCorpus (archivos individuales en una carpeta)
    static void loadNFCorpus(const std::string& dirPath, SearchEngine& engine);
};

#endif