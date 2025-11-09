project(r-type_server)

file(GLOB_RECURSE SERVER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE SERVER_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

# Exclude legacy network layer (replaced by hub implementation)
list(FILTER SERVER_SOURCES EXCLUDE REGEX "${CMAKE_CURRENT_SOURCE_DIR}/src/network/.*")
list(FILTER SERVER_HEADERS EXCLUDE REGEX "${CMAKE_CURRENT_SOURCE_DIR}/include/network/.*")

add_executable(r-type_server ${SERVER_SOURCES} ${SERVER_HEADERS})

# Include directories for headers
target_include_directories(r-type_server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Include engine headers
target_link_libraries(r-type_server PRIVATE engine)

# Use spdlog (Conan on Windows, system on Linux)
target_link_libraries(r-type_server PRIVATE spdlog::spdlog)

# SFML: prefer aggregator if available, else link required components
if(TARGET sfml::sfml)
    target_link_libraries(r-type_server PRIVATE sfml::sfml)
else()
    target_link_libraries(r-type_server PRIVATE sfml-network sfml-system)
endif()

# Define default server options (compile-time)
target_compile_definitions(r-type_server PRIVATE RTYPE_SERVER=1)

# Install rule (for CPack)
install(TARGETS r-type_server RUNTIME DESTINATION bin)