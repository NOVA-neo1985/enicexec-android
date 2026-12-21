cmake_minimum_required(VERSION 3.22.1)
project("eniexec")

set(CMAKE_CXX_STANDARD 17)

# include dobby for hooking
add_subdirectory(dobby)

add_library(eniexec SHARED
    main.cpp
    scanner.cpp
    hooks.cpp
    execute.cpp
)

target_include_directories(eniexec PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/dobby/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(eniexec
    dobby
    log
    dl
)