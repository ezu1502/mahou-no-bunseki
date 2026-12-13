# Configuração do projeto
cmake_minimum_required(VERSION 3.25)
project(Bunseki VERSION 0.2.0 LANGUAGES CXX) 

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(miniaudio STATIC # Adiciona o miniaudio como biblioteca
    external/miniaudio.cpp
)

target_include_directories(miniaudio PUBLIC # Adiciona a pasta external aos lugares que o compilador procura os headers
    external
)

add_library(buncore STATIC # Cria o target do buncore
    src/cpp/buntools.cpp
    src/cpp/dynamics.cpp
    src/cpp/spectral.cpp
    src/cpp/rhythm.cpp
)

target_link_libraries(buncore PRIVATE miniaudio) # Coloca o miniaudio como dependência do buncore

target_include_directories(buncore PUBLIC # Define include como diretório público de headers do buncore
    include
)