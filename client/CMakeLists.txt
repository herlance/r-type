project(r-type_client)

file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CLIENT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

# Remove AudioManager.cpp from sources (audio disabled)
list(REMOVE_ITEM CLIENT_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/AudioManager.cpp")

add_executable(r-type_client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

# Include directories for headers
target_include_directories(r-type_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(r-type_client PRIVATE engine)

# Use Conan-provided SFML
find_package(SFML REQUIRED)
target_link_libraries(r-type_client PRIVATE engine sfml::sfml)

# For debugging, expose macro
target_compile_definitions(r-type_client PRIVATE RTYPE_CLIENT=1)

install(TARGETS r-type_client RUNTIME DESTINATION bin)