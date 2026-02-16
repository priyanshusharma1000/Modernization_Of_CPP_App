cmake_minimum_required(VERSION 3.16)
project(LegacyWinCppService)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (UNIX)
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)

# Main binary
add_executable(legacy_service
    src/main.cpp
    src/logger.cpp
    src/file_reader.cpp
)

#------------------ TESTING ------------------
enable_testing()

add_executable(test_file_reader
    tests/test_file_reader.cpp
    src/file_reader.cpp
    src/logger.cpp
)

target_link_libraries(test_file_reader
    gtest
    gtest_main
    pthread
)

add_test(NAME FileReaderTests COMMAND test_file_reader)
