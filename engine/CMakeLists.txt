# Engine executable - ECS, ResourceManager, systems, headers
cmake_minimum_required(VERSION 3.22)
project(engine VERSION 0.1.0 LANGUAGES CXX)

# --- Options globales -------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Toolchain Conan (si disponible)
if(DEFINED CMAKE_TOOLCHAIN_FILE)
  message(STATUS "Using CMake toolchain: ${CMAKE_TOOLCHAIN_FILE}")
endif()

# Warnings et flags de compilation
if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Collecter tous les fichiers sources
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/network/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/engine/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/systems/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/components/*.cpp")
file(GLOB_RECURSE ENGINE_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

# Créer une bibliothèque statique engine (utilisée par serveur et client)
add_library(engine STATIC ${ENGINE_SOURCES} ${ENGINE_HEADERS})

# Include path: pour que l'engine trouve ses propres headers
target_include_directories(engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# C++ standard
target_compile_features(engine PUBLIC cxx_std_20)

# Link dependencies - Threads
find_package(Threads REQUIRED)
target_link_libraries(engine
    PUBLIC
        Threads::Threads
)

# Chercher les dépendances Conan
find_package(asio QUIET)
find_package(spdlog QUIET)

# Link dependencies
if(TARGET asio::asio)
  target_link_libraries(engine PUBLIC asio::asio)
  message(STATUS "Found Asio from Conan")
else()
  message(WARNING "Asio not found - engine may not compile properly")
endif()

if(TARGET spdlog::spdlog)
  target_link_libraries(engine PUBLIC spdlog::spdlog)
endif()