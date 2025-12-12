cmake_minimum_required(VERSION 3.16)
project(BalagurFate3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${CMAKE_SOURCE_DIR}/inc)

file(GLOB ALL_SRC_FILES ${CMAKE_SOURCE_DIR}/src/*.cpp)


set(LIB_SRC_FILES ${ALL_SRC_FILES})
list(FILTER LIB_SRC_FILES EXCLUDE REGEX "main\\.cpp$")
list(FILTER LIB_SRC_FILES EXCLUDE REGEX "test_.*\\.cpp")

add_executable(BalagurFate3 ${LIB_SRC_FILES} ${CMAKE_SOURCE_DIR}/src/main.cpp)
target_link_libraries(BalagurFate3 pthread)

enable_testing()
find_package(GTest REQUIRED)
file(GLOB TEST_SRC ${CMAKE_SOURCE_DIR}/tests/*.cpp)

add_executable(UnitTests ${TEST_SRC} ${LIB_SRC_FILES})
target_link_libraries(UnitTests GTest::gtest_main pthread)

include(GoogleTest)
gtest_discover_tests(UnitTests)