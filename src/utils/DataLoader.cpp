#include "../../include/utils/DataLoader.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <dirent.h>
#include <vector>

void DataLoader::loadNFCorpus(const std::string& dirPath, SearchEngine& engine) {
    std::cout << "[LOADER] Leyendo NFCorpus dataset desde: " << dirPath << std::endl;
    
    DIR *dir;
    struct dirent *ent;
    int count = 0;

    if ((dir = opendir(dirPath.c_str())) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            std::string filename = ent->d_name;
            if (filename.length() > 4 && filename.substr(filename.length() - 4) == ".txt") {
                // Formato esperado: doc_MED-123.txt
                size_t pos = filename.find("MED-");
                if (pos != std::string::npos) {
                    std::string idStr = filename.substr(pos + 4);
                    size_t dotPos = idStr.find(".");
                    if (dotPos != std::string::npos) {
                        idStr = idStr.substr(0, dotPos);
                        try {
                            int id = std::stoi(idStr);
                            
                            std::string fullPath = dirPath + "/" + filename;
                            std::ifstream file(fullPath);
                            if (file.is_open()) {
                                std::stringstream buffer;
                                buffer << file.rdbuf();
                                engine.addDocument(id, buffer.str());
                                count++;
                            }
                        } catch (...) {
                            std::cerr << "[WARN] No se pudo procesar ID de archivo: " << filename << std::endl;
                        }
                    }
                }
            }
        }
        closedir(dir);
    } else {
        std::cerr << "[ERROR] No se pudo abrir el directorio: " << dirPath << std::endl;
    }
    std::cout << "[LOADER] Cargados " << count << " documentos." << std::endl;
}

void DataLoader::loadCranfield(const std::string& filepath, SearchEngine& engine) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "[ERROR] No se pudo abrir el archivo: " << filepath << std::endl;
        return;
    }

    std::string line;
    int currentDocId = 0;
    std::stringstream contentBuffer;
    bool readingText = false;

    std::cout << "[LOADER] Leyendo Cranfield dataset..." << std::endl;

    while (std::getline(file, line)) {
        // Detectar inicio de documento (.I ID)
        if (line.rfind(".I", 0) == 0) {
            // Guardar documento anterior si existe
            if (currentDocId > 0) {
                engine.addDocument(currentDocId, contentBuffer.str());
                contentBuffer.str(""); // Limpiar buffer
                contentBuffer.clear();
            }
            // Leer nuevo ID
            currentDocId = std::stoi(line.substr(3));
            readingText = false;
        } 
        // Detectar inicio de contenido (.W = Cuerpo, .T = Titulo)
        else if (line.rfind(".W", 0) == 0 || line.rfind(".T", 0) == 0) {
            readingText = true;
        }
        else if (readingText) {
            // Evitar leer otras etiquetas como .A (Autor) o .B (Bibliografia)
            if (line.rfind(".", 0) == 0) { 
                readingText = false; 
            } else {
                contentBuffer << line << " ";
            }
        }
    }
    
    // Guardar el último documento
    if (currentDocId > 0) {
        engine.addDocument(currentDocId, contentBuffer.str());
    }

    std::cout << "[LOADER] Carga finalizada. Total documentos procesados." << std::endl;
    file.close();
}