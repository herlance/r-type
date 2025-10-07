project(r-type_client)

file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CLIENT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

add_executable(r-type_client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

# Engine temporairement désactivé
# target_link_libraries(r-type_client PRIVATE engine)

# Use SFML from Conan - use individual component targets and add explicit lib paths
target_link_libraries(r-type_client PRIVATE 
    sfml-graphics 
    sfml-window 
    sfml-system
    sfml-network
)

# Link audio component as well
target_link_libraries(r-type_client PRIVATE 
    sfml-audio
)

# Add explicit SFML library directory and links
target_link_directories(r-type_client PRIVATE 
    "/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/lib"
)
target_link_libraries(r-type_client PRIVATE 
    sfml-graphics
    sfml-window
    sfml-system
)

# Add explicit SFML include directory from Conan package
target_include_directories(r-type_client PRIVATE 
    "/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/include"
)

# For debugging, expose macro
target_compile_definitions(r-type_client PRIVATE RTYPE_CLIENT=1)

install(TARGETS r-type_client RUNTIME DESTINATION bin)