cmake_minimum_required(VERSION 3.10)
project(ListSerializer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

add_executable(list_serializer
    src/main.cpp
    src/parser.cpp
    src/list_builder.cpp
    src/serializer.cpp
)

target_include_directories(list_serializer PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# Tests (без внешних зависимостей)
enable_testing()

add_executable(list_serializer_tests
    tests/test_main.cpp
    src/parser.cpp
    src/list_builder.cpp
    src/serializer.cpp
)

target_include_directories(list_serializer_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/tests/include
)

add_test(NAME list_serializer_tests COMMAND list_serializer_tests)
