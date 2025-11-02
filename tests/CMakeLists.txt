# Tests configuration for R-Type project
cmake_minimum_required(VERSION 3.22)

# Find GTest (already found by parent CMakeLists.txt)
if(NOT GTest_FOUND)
    message(FATAL_ERROR "GTest not found. Tests require GTest.")
endif()

# Enable testing
enable_testing()

# Test executables
set(TEST_SOURCES
    test_registry.cpp
    test_components.cpp
    test_systems.cpp
    test_serialization.cpp
    test_gameengine.cpp
)

# Registry tests
add_executable(test_registry test_registry.cpp)
target_link_libraries(test_registry PRIVATE engine GTest::gtest GTest::gtest_main)
target_include_directories(test_registry PRIVATE ${CMAKE_SOURCE_DIR}/engine/include)
add_test(NAME RegistryTests COMMAND test_registry)

# Components tests
add_executable(test_components test_components.cpp)
target_link_libraries(test_components PRIVATE engine GTest::gtest GTest::gtest_main)
target_include_directories(test_components PRIVATE ${CMAKE_SOURCE_DIR}/engine/include)
add_test(NAME ComponentTests COMMAND test_components)

# Systems tests
add_executable(test_systems test_systems.cpp)
target_link_libraries(test_systems PRIVATE engine GTest::gtest GTest::gtest_main)
target_include_directories(test_systems PRIVATE ${CMAKE_SOURCE_DIR}/engine/include)
add_test(NAME SystemTests COMMAND test_systems)

# Serialization tests
add_executable(test_serialization test_serialization.cpp)
target_link_libraries(test_serialization PRIVATE engine GTest::gtest GTest::gtest_main)
target_include_directories(test_serialization PRIVATE ${CMAKE_SOURCE_DIR}/engine/include)
add_test(NAME SerializationTests COMMAND test_serialization)

# GameEngine tests
add_executable(test_gameengine test_gameengine.cpp)
target_link_libraries(test_gameengine PRIVATE engine GTest::gtest GTest::gtest_main)
target_include_directories(test_gameengine PRIVATE ${CMAKE_SOURCE_DIR}/engine/include)
add_test(NAME GameEngineTests COMMAND test_gameengine)

