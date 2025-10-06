project(r-type_server)

file(GLOB_RECURSE SERVER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE SERVER_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

add_executable(r-type_server ${SERVER_SOURCES} ${SERVER_HEADERS})

# Include directories for headers
target_include_directories(r-type_server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Engine temporairement désactivé
# target_link_libraries(r-type_server PRIVATE engine)

# Server might want logging library or other deps provided by Conan/vcpkg
# Example: if spdlog is available as target, link it:
if(TARGET spdlog::spdlog)
  target_link_libraries(r-type_server PRIVATE spdlog::spdlog)
endif()

# Define default server options (compile-time)
target_compile_definitions(r-type_server PRIVATE RTYPE_SERVER=1)

# Install rule (for CPack)
install(TARGETS r-type_server RUNTIME DESTINATION bin)
