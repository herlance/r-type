# Engine (lib statique) : ECS, ResourceManager, systems, headers
project(engine)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/network/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/systems/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/components/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
file(GLOB_RECURSE ENGINE_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")


add_library(engine STATIC ${ENGINE_SOURCES} ${ENGINE_HEADERS})

# Include path: consommateurs (client & server) ont accès aux headers publics
target_include_directories(engine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>   # si on installe la lib
)

# C++ standard (hérité du parent normalement, mais explicite)
target_compile_features(engine PUBLIC cxx_std_20)

# Link dependencies that engine needs (Asio, threads...). Prefer package-manager provided targets.
find_package(Threads REQUIRED)
target_link_libraries(engine PRIVATE Threads::Threads)

# If Asio or Boost::asio imported target exists, link it. Package manager should provide these.
if(TARGET Asio::asio)
  target_link_libraries(engine PUBLIC Asio::asio)
elseif(TARGET Boost::asio)
  target_link_libraries(engine PUBLIC Boost::asio)
endif()

# Expose a define for engine users (exemple)
target_compile_definitions(engine PUBLIC RTYPE_ENGINE=1)

# Small install (optional)
install(TARGETS engine EXPORT engineTargets ARCHIVE DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)