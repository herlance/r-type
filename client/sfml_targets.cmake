# Helper script to create SFML library targets
# This maps the names used in CMakeLists.txt to the actual library files

# Create imported targets for SFML libraries
add_library(sfml-graphics SHARED IMPORTED)
set_target_properties(sfml-graphics PROPERTIES
    IMPORTED_LOCATION "/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/lib/libsfml-graphics.so"
)

add_library(sfml-window SHARED IMPORTED)
set_target_properties(sfml-window PROPERTIES
    IMPORTED_LOCATION "/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/lib/libsfml-window.so"
)

add_library(sfml-system SHARED IMPORTED)
set_target_properties(sfml-system PROPERTIES
    IMPORTED_LOCATION "/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/lib/libsfml-system.so"
)

add_library(sfml-network SHARED IMPORTED)
set_target_properties(sfml-network PROPERTIES
    IMPORTED_LOCATION "/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/lib/libsfml-network.so"
)

add_library(sfml-audio SHARED IMPORTED)
set_target_properties(sfml-audio PROPERTIES
    IMPORTED_LOCATION "/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/lib/libsfml-audio.so"
)