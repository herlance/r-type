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

# --- Import Conan dependencies -------------------
# Import all the packages from Conan (except SFML which has target issues)
find_package(asio REQUIRED)
find_package(spdlog REQUIRED)
find_package(GTest REQUIRED)

# Manually include SFML Conan files since find_package fails
## Workaround: ensure an opengl::opengl target exists before including
## the Conan-generated SFML targets. On some macOS setups the OpenGL
## imported target isn't available early enough which breaks the
## SFML target generation.
if(NOT TARGET opengl::opengl)
  find_package(OpenGL QUIET)
  if(TARGET OpenGL::GL)
    add_library(opengl::opengl INTERFACE IMPORTED)
    target_link_libraries(opengl::opengl INTERFACE OpenGL::GL)
  else()
    add_library(opengl::opengl INTERFACE IMPORTED)
    if(APPLE)
      # Link the Apple OpenGL framework as a fallback
      target_link_libraries(opengl::opengl INTERFACE "-framework OpenGL")
    endif()
  endif()

if(NOT TARGET opengl_DEPS_TARGET)
  # Some generated SFML targets may reference opengl_DEPS_TARGET; provide a
  # simple imported interface target that links the system OpenGL/framework.
  add_library(opengl_DEPS_TARGET INTERFACE IMPORTED)
  if(TARGET OpenGL::GL)
    target_link_libraries(opengl_DEPS_TARGET INTERFACE OpenGL::GL)
  elseif(APPLE)
    target_link_libraries(opengl_DEPS_TARGET INTERFACE "-framework OpenGL")
  endif()
endif()
endif()

if(EXISTS "${CMAKE_BINARY_DIR}/SFMLTargets.cmake")
    include("${CMAKE_BINARY_DIR}/SFMLTargets.cmake")
    include("${CMAKE_BINARY_DIR}/SFML-Target-release.cmake")
    message(STATUS "SFML targets loaded manually")
endif()

# Note: SFML targets are created automatically by CMakeDeps and available as sfml::sfml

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
# install(TARGETS r-type_server RUNTIME DESTINATION bin)  # No targets to install for now
include(CPack)
