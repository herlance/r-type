project(r-type_client)

file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CLIENT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

add_executable(r-type_client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

# Include directories for headers
target_include_directories(r-type_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(r-type_client PRIVATE engine)

# Attempt to link SFML if available (prefer package manager to provide SFML::Graphics)
find_package(SFML 2.5 COMPONENTS network graphics window system audio QUIET)
if(SFML_FOUND)
  target_link_libraries(r-type_client PRIVATE engine sfml-network sfml-graphics sfml-window sfml-system sfml-audio)
else()
  message(FATAL_ERROR "SFML (avec network) n'a pas été trouvé. Installez les libs dev SFML ou configurez votre package manager.")
endif()

# For debugging, expose macro
target_compile_definitions(r-type_client PRIVATE RTYPE_CLIENT=1)

install(TARGETS r-type_client RUNTIME DESTINATION bin)