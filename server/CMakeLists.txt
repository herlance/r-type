# Serveur : construction de l'exécutable côté serveur

set(SERVER_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GameState.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hub/HubServer.cpp
)

# Rechercher les dépendances nécessaires (provenant de Conan)
find_package(asio QUIET)
find_package(spdlog QUIET)
find_package(libudev QUIET)

add_executable(r-type_server ${SERVER_SOURCES})

target_include_directories(r-type_server
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(r-type_server
    PRIVATE
        engine
)

if(TARGET asio::asio)
    target_link_libraries(r-type_server PRIVATE asio::asio)
endif()

if(TARGET spdlog::spdlog)
    target_link_libraries(r-type_server PRIVATE spdlog::spdlog)
endif()

if(TARGET libudev::libudev)
    target_link_libraries(r-type_server PRIVATE libudev::libudev)
endif()

if(TARGET sfml::sfml)
    target_link_libraries(r-type_server PRIVATE sfml::sfml)
endif()

target_compile_definitions(r-type_server PRIVATE RTYPE_SERVER=1)
