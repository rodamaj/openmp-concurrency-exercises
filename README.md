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
| `exercises/pi/` | Monte Carlo approximation of π | Original algorithm with portable C++ timing. |
| `exercises/histogram/` | Parallel histogram generation | Based on a course-provided serial structure. |
| `exercises/merge-sort/` | Bottom-up parallel merge sort | Original algorithm with portable C++ timing. |
| `exercises/perfect-numbers/` | Parallel search for perfect numbers | Standalone OpenMP program. |
| `exercises/dining-philosophers/` | Dining philosophers simulation | Includes its recovered support header. |
| `exercises/dining-philosophers-simple/` | Earlier dining philosophers variant | Portable snapshot without the old Visual Studio `pch.h`. |
| `exercises/smokers/` | Cigarette smokers problem | Includes two variants and their random-number helper. |
| `exercises/producer-consumer/` | Producer/consumer synchronization | Writes per-thread output files. |
| `exercises/santa-claus/` | Santa Claus synchronization problem | Original simulation ported away from Windows APIs; credits Josue Amador and Ignacio Arroyo. |
| `docs/openmp-exercises.pdf` | Original exercise specification | Course context and requirements. |

Only credits explicitly present in the recovered source are stated above.
Student identification numbers were removed during recovery.

## Technologies

- C++11
- OpenMP
- CMake
- Standard C++ random-number and timing facilities

## Build

An OpenMP-capable C++ compiler is required. On macOS with Apple Clang, install
the Homebrew runtime first:

```sh
brew install libomp
```

CMake 3.16 or later is used to configure and build the project:

```sh
cmake -S . -B cmake-build
cmake --build cmake-build --parallel
```

All exercises are now built on Windows, macOS, and other Unix-like systems
when the compiler provides OpenMP.

Each generated executable is independent. Most programs prompt for parameters
or document their expected command-line arguments near `main`.

## Current status and limitations

- The source is preserved as coursework rather than rewritten into a unified
  application.
- No original automated test suite was present.
- Some sources contain encoding artifacts in Spanish comments and output.
- The three former Windows exercises preserve their original algorithms and
  therefore also preserve their assumptions and concurrency limitations.
- The exercise specification includes an additional Floyd-Warshall task, but
  no clearly student-authored solution to that task was found.

## Recovery note

This repository was recovered from an old university course directory.
Instructor example bundles, OpenMP manuals, archives, generated Visual Studio
state, empty templates, and unrelated C++ material were intentionally omitted.
