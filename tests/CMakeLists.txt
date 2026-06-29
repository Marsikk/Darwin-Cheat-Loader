cmake_minimum_required(VERSION 3.14)
project(DarwinCheatLoaderTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Test executable
add_executable(run_tests
    test_main.cpp
    test_crypt.cpp
    test_replaceAll.cpp
    test_xorstr.cpp
)

target_include_directories(run_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_test(NAME unit_tests COMMAND run_tests)
