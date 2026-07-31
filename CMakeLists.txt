cmake_minimum_required(VERSION 3.16)
project(openmp_concurrency_exercises LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    find_program(HOMEBREW_EXECUTABLE brew)
    if(HOMEBREW_EXECUTABLE)
        execute_process(
            COMMAND "${HOMEBREW_EXECUTABLE}" --prefix libomp
            OUTPUT_VARIABLE HOMEBREW_LIBOMP_PREFIX
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
    endif()

    find_path(
        OpenMP_CXX_INCLUDE_DIR
        omp.h
        HINTS "${HOMEBREW_LIBOMP_PREFIX}/include"
    )
    find_library(
        OpenMP_omp_LIBRARY
        NAMES omp
        HINTS "${HOMEBREW_LIBOMP_PREFIX}/lib"
    )

    if(OpenMP_CXX_INCLUDE_DIR AND OpenMP_omp_LIBRARY)
        set(OpenMP_CXX_FLAGS "-Xpreprocessor -fopenmp" CACHE STRING "" FORCE)
        set(OpenMP_CXX_LIB_NAMES "omp" CACHE STRING "" FORCE)
    endif()
endif()

find_package(OpenMP REQUIRED)

function(add_openmp_exercise target source)
    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE OpenMP::OpenMP_CXX)
endfunction()

add_openmp_exercise(histogram exercises/histogram/histogram.cpp)
add_openmp_exercise(perfect_numbers exercises/perfect-numbers/perfect_numbers.cpp)
add_openmp_exercise(dining_philosophers exercises/dining-philosophers/main.cpp)
add_openmp_exercise(smokers exercises/smokers/smokers.cpp)
add_openmp_exercise(smokers_variant exercises/smokers/smokers_variant.cpp)
add_openmp_exercise(producer_consumer exercises/producer-consumer/producer_consumer.cpp)
add_openmp_exercise(pi exercises/pi/pi.cpp)
add_openmp_exercise(merge_sort exercises/merge-sort/merge_sort.cpp)
add_openmp_exercise(santa_claus exercises/santa-claus/santa_claus.cpp)
add_openmp_exercise(dining_philosophers_simple exercises/dining-philosophers-simple/dining_philosophers_simple.cpp)
