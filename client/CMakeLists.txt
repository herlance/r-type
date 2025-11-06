project(r-type_client)

file(GLOB_RECURSE CLIENT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE CLIENT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

# Include AudioManager.cpp so audio can be enabled
# If you want to disable audio, uncomment the next line
list(REMOVE_ITEM CLIENT_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/AudioManager.cpp")

add_executable(r-type_client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

# Include directories for headers
target_include_directories(r-type_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Use Conan-provided SFML and map configs to the shipped release binaries
# Request explicit SFML components including audio (needed for VoiceChat)
find_package(SFML 2.6 COMPONENTS system window graphics network audio REQUIRED)
foreach(_sfml_target IN ITEMS sfml::sfml sfml-graphics sfml-window sfml-network sfml-audio sfml-system)
    if(TARGET ${_sfml_target})
        set_property(TARGET ${_sfml_target} PROPERTY MAP_IMPORTED_CONFIG_DEBUG Release)
        set_property(TARGET ${_sfml_target} PROPERTY MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release)
        set_property(TARGET ${_sfml_target} PROPERTY MAP_IMPORTED_CONFIG_MINSIZEREL Release)
    endif()
endforeach()
## Link SFML: prefer Conan-provided alias 'sfml::sfml' when available, otherwise
## link the component targets provided by the system SFML (SFML::Audio, etc.).
if(TARGET sfml::sfml)
    target_link_libraries(r-type_client PRIVATE engine sfml::sfml)
else()
    # System SFML may export component targets without the SFML:: namespace (e.g. sfml-audio)
    target_link_libraries(r-type_client PRIVATE engine sfml-audio sfml-network sfml-graphics sfml-window sfml-system)
endif()

# Try to link against system/Conan-provided opus library if available
find_library(OPUS_LIB opus)
if(OPUS_LIB)
    target_link_libraries(r-type_client PRIVATE ${OPUS_LIB})
else()
    message(WARNING "libopus not found by CMake find_library(opus). VoiceChat may fail to link at runtime if opus is missing.")
endif()

# Try pkg-config to find opus (provides include dirs as well)
include(FindPkgConfig)
pkg_check_modules(OPUS_PKG opus)
if(OPUS_PKG_FOUND)
    message(STATUS "Found opus via pkg-config: ${OPUS_PKG_INCLUDE_DIRS}")
    target_include_directories(r-type_client PRIVATE ${OPUS_PKG_INCLUDE_DIRS})
    target_link_libraries(r-type_client PRIVATE ${OPUS_PKG_LIBRARIES})
    target_compile_definitions(r-type_client PRIVATE HAVE_OPUS=1)
endif()

# Try to link against plain sfml-audio if available on the system (some setups provide separate target)
find_library(SFML_AUDIO_LIB sfml-audio)
if(SFML_AUDIO_LIB)
    message(STATUS "Linking against system sfml-audio: ${SFML_AUDIO_LIB}")
    target_link_libraries(r-type_client PRIVATE ${SFML_AUDIO_LIB})
endif()

# For debugging, expose macro
target_compile_definitions(r-type_client PRIVATE RTYPE_CLIENT=1)

# Link against Opus provided by Conan (CMakeDeps creates target Opus::opus)
if(TARGET Opus::opus)
    message(STATUS "Linking client with Opus::opus (Conan)")
    target_link_libraries(r-type_client PRIVATE Opus::opus)
    target_compile_definitions(r-type_client PRIVATE HAVE_OPUS=1)
else()
    message(STATUS "Opus target not found via CMakeDeps; client will use PCM fallback unless system opus found")
endif()

install(TARGETS r-type_client RUNTIME DESTINATION bin)