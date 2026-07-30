cmake_minimum_required(VERSION 3.16)
project(openmp_concurrency_exercises LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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

if(WIN32)
    add_openmp_exercise(pi exercises/pi/pi.cpp)
    add_openmp_exercise(merge_sort exercises/merge-sort/merge_sort.cpp)
    add_openmp_exercise(santa_claus exercises/santa-claus/santa_claus.cpp)
endif()

# dining-philosophers-simple is preserved as a legacy Visual Studio snapshot.
# Its original precompiled-header dependency (pch.h) was not present.
