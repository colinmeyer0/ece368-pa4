cmake_minimum_required(VERSION 3.20)
project(pa4 LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# library
add_library(pa4_lib
    src/file_io.c
    src/tree.c
)
target_include_directories(pa4_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# main executable
add_executable(main src/main.c)
target_link_libraries(main PRIVATE pa4_lib)
