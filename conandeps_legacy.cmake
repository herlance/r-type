message(STATUS "Conan: Using CMakeDeps conandeps_legacy.cmake aggregator via include()")
message(STATUS "Conan: It is recommended to use explicit find_package() per dependency instead")

find_package(SFML)
find_package(asio)
find_package(spdlog)
find_package(GTest)

set(CONANDEPS_LEGACY  sfml::sfml  asio::asio  spdlog::spdlog  gtest::gtest )