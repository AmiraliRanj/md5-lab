cmake_minimum_required(VERSION 3.20)

project(md5_education VERSION 1.0.0 LANGUAGES CXX)

add_library(md5 STATIC
    src/md5.cpp
)

target_include_directories(md5
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(md5 PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(md5 PRIVATE /W4 /permissive-)
else()
    target_compile_options(md5 PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_executable(md5_demo app/md5_demo.cpp)
target_link_libraries(md5_demo PRIVATE md5)

enable_testing()

add_executable(md5_tests tests/md5_tests.cpp)
target_link_libraries(md5_tests PRIVATE md5)
add_test(NAME md5_tests COMMAND md5_tests)
