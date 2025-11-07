project(r-type_server)

file(GLOB_RECURSE SERVER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
file(GLOB_RECURSE SERVER_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)

add_executable(r-type_server ${SERVER_SOURCES} ${SERVER_HEADERS})

target_include_directories(r-type_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# SFML network + system for sockets & threads
find_package(SFML REQUIRED COMPONENTS network system)

target_link_libraries(r-type_server PRIVATE
    engine
    sfml-network
    sfml-system
)

target_compile_definitions(r-type_server PRIVATE RTYPE_SERVER=1)

install(TARGETS r-type_server RUNTIME DESTINATION bin)
