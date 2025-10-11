project(r-type_client)

file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CLIENT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

add_executable(r-type_client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

# Include directories for our local headers
target_include_directories(r-type_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Lier contre le paquet SFML agrégé fourni par Conan (sfml::sfml)
find_package(SFML 2.6 COMPONENTS system window graphics network audio REQUIRED)

target_link_libraries(r-type_client
    PRIVATE
        sfml-system
        sfml-window
        sfml-graphics
        sfml-audio
        sfml-network
)


# For debugging, expose macro
target_compile_definitions(r-type_client PRIVATE RTYPE_CLIENT=1)

install(TARGETS r-type_client RUNTIME DESTINATION bin)