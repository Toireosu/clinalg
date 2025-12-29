cmake_minimum_required(VERSION 4.0)
project(linalg)

include(CTest)
enable_testing()


set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_CLANG_TIDY
clang-tidy;
-warnings-as-errors=*
)

add_library(linalg)
set_property(TARGET linalg PROPERTY C_STANDARD 99)

target_sources(linalg
    PRIVATE
        src/la_error.c
        src/la_vector.c   
        src/la_matrix.c
        src/la_quaternion.c
        src/la_trig.c
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
            include
        FILES
            include/la_vector.h
            include/la_error.h
            include/la_matrix.h
            include/la_quaternion.h
            include/la_defs.h
            include/la_trig.h
)

add_subdirectory(tests)

