cmake_minimum_required(VERSION 3.10)
project(SearchEngineTesis)

# Estandar C++17 (Requerimiento RNF-03)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Incluir cabeceras
include_directories(include)

# Definir fuentes
set(SOURCES
    src/core/SearchEngine.cpp
    src/index/HashStrategy.cpp
    src/index/TrieStrategy.cpp
    src/utils/DataLoader.cpp
    src/ui/CLI.cpp
    main.cpp
)

# Crear ejecutable
add_executable(run_engine ${SOURCES})