# OpenMP and concurrency exercises

A recovered collection of related C++ exercises from **CI-0117: Programación
paralela y concurrente**, taught at the University of Costa Rica in the second
semester of 2019.

The exercises explore data parallelism and classic synchronization problems
using OpenMP. Exact duplicates from several course folders were consolidated
into one repository instead of creating a repository per exercise.

## Contents

| Directory | Topic | Notes |
| --- | --- | --- |
| `exercises/pi/` | Monte Carlo approximation of π | Uses Windows timing APIs. |
| `exercises/histogram/` | Parallel histogram generation | Based on a course-provided serial structure. |
| `exercises/merge-sort/` | Bottom-up parallel merge sort | Uses Windows timing APIs. |
| `exercises/perfect-numbers/` | Parallel search for perfect numbers | Standalone OpenMP program. |
| `exercises/dining-philosophers/` | Dining philosophers simulation | Includes its recovered support header. |
| `exercises/dining-philosophers-simple/` | Earlier dining philosophers variant | Depends on a missing Visual Studio `pch.h`. |
| `exercises/smokers/` | Cigarette smokers problem | Includes two variants and their random-number helper. |
| `exercises/producer-consumer/` | Producer/consumer synchronization | Writes per-thread output files. |
| `exercises/santa-claus/` | Santa Claus synchronization problem | Windows-specific; credits Josue Amador and Ignacio Arroyo. |
| `docs/openmp-exercises.pdf` | Original exercise specification | Course context and requirements. |

Only credits explicitly present in the recovered source are stated above.
Student identification numbers were removed during recovery.

## Technologies

- C++11
- OpenMP
- CMake
- Visual Studio/Windows APIs in three recovered programs

## Build

An OpenMP-capable compiler and CMake 3.16 or later are required:

```sh
cmake -S . -B build
cmake --build build
```

On non-Windows systems, CMake omits the programs that include `windows.h`.
The `dining-philosophers-simple` snapshot is preserved but is not added as a
build target because its original precompiled header was missing.

Each generated executable is independent. Most programs prompt for parameters
or document their expected command-line arguments near `main`.

## Current status and limitations

- The source is preserved as coursework rather than rewritten into a unified
  application.
- No original automated test suite was present.
- Several programs assume Visual Studio or Windows timing APIs.
- Some sources contain encoding artifacts in Spanish comments and output.
- The local recovery environment did not provide an OpenMP development
  runtime, so complete builds could not be performed there.
- The exercise specification includes an additional Floyd-Warshall task, but
  no clearly student-authored solution to that task was found.

## Recovery note

This repository was recovered from an old university course directory.
Instructor example bundles, OpenMP manuals, archives, generated Visual Studio
state, empty templates, and unrelated C++ material were intentionally omitted.
