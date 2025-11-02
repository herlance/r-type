project(r-type_client)

file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CLIENT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

# Include AudioManager.cpp so audio can be enabled
# If you want to disable audio, uncomment the next line
# list(REMOVE_ITEM CLIENT_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/AudioManager.cpp")

add_executable(r-type_client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

# Include directories for headers
target_include_directories(r-type_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Use Conan-provided SFML and map configs to the shipped release binaries
find_package(SFML REQUIRED)
foreach(_sfml_target IN ITEMS sfml::sfml sfml-graphics sfml-window sfml-network sfml-audio sfml-system)
    if(TARGET ${_sfml_target})
        set_property(TARGET ${_sfml_target} PROPERTY MAP_IMPORTED_CONFIG_DEBUG Release)
        set_property(TARGET ${_sfml_target} PROPERTY MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release)
        set_property(TARGET ${_sfml_target} PROPERTY MAP_IMPORTED_CONFIG_MINSIZEREL Release)
    endif()
endforeach()
target_link_libraries(r-type_client PRIVATE engine sfml::sfml)

# For debugging, expose macro
target_compile_definitions(r-type_client PRIVATE RTYPE_CLIENT=1)

install(TARGETS r-type_client RUNTIME DESTINATION bin)