# CMake minimum et déclaration du projet
cmake_minimum_required(VERSION 3.22)
project(r-type
    VERSION 0.1.0
    DESCRIPTION "R-Type networked - server + client"
    LANGUAGES CXX)

# --- Options globales -------------------------
# Standard C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options utiles
option(ENABLE_SANITIZERS "Build with AddressSanitizer/UBSan (Debug only)" OFF)
option(BUILD_TESTS "Enable building tests" ON)

# Pour rendre build reproductible : définir dossier de sortie
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Conan packages ship release binaries only; map other configs to Release to
# avoid missing IMPORTED_LOCATION when configuring Debug builds.
set(CMAKE_MAP_IMPORTED_CONFIG_DEBUG Release)
set(CMAKE_MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release)
set(CMAKE_MAP_IMPORTED_CONFIG_MINSIZEREL Release)

# --- Toolchain / package manager hint -------------
# Note: on préfère utiliser un package manager (Conan ou vcpkg).
# Exemple d'usage (Conan v2) :
#   conan install . --profile <profile> --output-folder=build --build=missing
#   cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
# Pour vcpkg :
#   cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg.cmake

if(DEFINED CMAKE_TOOLCHAIN_FILE)
  message(STATUS "Using CMake toolchain: ${CMAKE_TOOLCHAIN_FILE}")
endif()

# Make sure CMake can locate Conan-generated package config files (CMakeDeps)
# Conan's CMakeDeps places *_config.cmake files in the build output directory.
# Add the build directory to CMAKE_PREFIX_PATH so find_package() can find them.
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_BINARY_DIR}")

# --- Dependencies (Conan) ---------------------------
# Find all dependencies provided by Conan
## Require SFML components explicitly so the SFMLConfig.cmake is called with components
## This ensures audio (for VoiceChat) and network are available to targets.
find_package(SFML 2.6 COMPONENTS system window graphics network audio REQUIRED)
find_package(asio REQUIRED)
find_package(spdlog REQUIRED)
if(BUILD_TESTS)
  find_package(GTest REQUIRED)
endif()

# --- Warnings & compilation flags -------------------
if(MSVC)
  # Visual Studio specific flags
  add_compile_options(/W4 /WX)
else()
  # GCC/Clang flags
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
  if(ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
  endif()
endif()

# --- Subprojects -----------------------------------
# Structure recommandée :
#  /engine
#  /server
#  /client
add_subdirectory(engine)
add_subdirectory(server)
add_subdirectory(client)

# --- Tests (optionnel) ----------------------------
if(BUILD_TESTS)
  enable_testing()
  if(EXISTS "${CMAKE_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
  endif()
endif()

# --- Packaging (CPack) ----------------------------
include(InstallRequiredSystemLibraries)
set(CPACK_GENERATOR "ZIP")
set(CPACK_PACKAGE_NAME "r-type")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
install(TARGETS r-type_server r-type_client RUNTIME DESTINATION bin)
include(CPack)