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

# Link SFML using Conan
find_package(SFML REQUIRED)

# Manually add SFML include directories and libraries with explicit linking
target_include_directories(r-type_client PRIVATE ${sfml_INCLUDE_DIRS_RELEASE})
target_link_directories(r-type_client PRIVATE ${sfml_LIB_DIRS_RELEASE})
target_link_libraries(r-type_client PRIVATE 
    -lsfml-graphics 
    -lsfml-audio 
    -lsfml-network 
    -lsfml-window 
    -lsfml-system
    ${sfml_SYSTEM_LIBS_RELEASE}
)

# For debugging, expose macro
target_compile_definitions(r-type_client PRIVATE RTYPE_CLIENT=1)

install(TARGETS r-type_client RUNTIME DESTINATION bin)
