cmake_minimum_required(VERSION 3.16)
project(r-type_client)

file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CLIENT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

# Include AudioManager.cpp so audio can be enabled
# If you want to disable audio, uncomment the next line
list(REMOVE_ITEM CLIENT_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/AudioManager.cpp")

add_executable(r-type_client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

# Include directories for headers
target_include_directories(r-type_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/engine/include
)

# Find SFML
find_package(SFML 2.5 COMPONENTS system window graphics network audio REQUIRED)

# Link libraries: prefer imported targets when available, fallback otherwise
if (TARGET SFML::Graphics)
    target_link_libraries(r-type_client
        PRIVATE
        engine
        SFML::Graphics
        SFML::Network
        SFML::Window
        SFML::System
        SFML::Audio
    )
elseif (DEFINED SFML_LIBRARIES)
    target_link_libraries(r-type_client
        PRIVATE
        engine
        ${SFML_LIBRARIES}
    )
else()
    target_link_libraries(r-type_client
        PRIVATE
        engine
        sfml-graphics
        sfml-network
        sfml-window
        sfml-system
        sfml-audio
    )
endif()