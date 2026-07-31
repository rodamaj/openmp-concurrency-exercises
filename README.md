# OpenMP and Concurrency Exercises

A collection of C++ exercises from **CI-0117: Programación Paralela y
Concurrente**, taught at the University of Costa Rica during the second
semester of 2019.

The programs explore data parallelism and classic synchronization problems
with OpenMP. Each exercise builds as an independent executable, and the source
retains the structure of the original coursework.

## Exercises

| CMake target | Topic | Source |
| --- | --- | --- |
| `pi` | Monte Carlo approximation of π | `exercises/pi/` |
| `histogram` | Parallel histogram generation | `exercises/histogram/` |
| `merge_sort` | Bottom-up parallel merge sort | `exercises/merge-sort/` |
| `perfect_numbers` | Parallel search for perfect numbers | `exercises/perfect-numbers/` |
| `dining_philosophers` | Dining philosophers simulation | `exercises/dining-philosophers/` |
| `dining_philosophers_simple` | Earlier dining philosophers variant | `exercises/dining-philosophers-simple/` |
| `smokers` | Cigarette smokers problem | `exercises/smokers/smokers.cpp` |
| `smokers_variant` | Cigarette smokers variant | `exercises/smokers/smokers_variant.cpp` |
| `producer_consumer` | Producer/consumer synchronization | `exercises/producer-consumer/` |
| `santa_claus` | Santa Claus synchronization problem | `exercises/santa-claus/` |

## Requirements

- [CMake](https://cmake.org/download/) 3.16 or later
- A C++ compiler with C++11 and OpenMP support
- An OpenMP runtime supported by the selected compiler

### Linux and other Unix-like systems

Install CMake and a C++ compiler through the operating system's package
manager. GCC normally provides OpenMP through `libgomp`. Clang installations
may require the LLVM `libomp` package separately.

### macOS

Apple Clang requires a separate OpenMP runtime. With
[Homebrew](https://brew.sh/):

```sh
brew install cmake libomp
```

The CMake configuration detects Homebrew's
[`libomp`](https://formulae.brew.sh/formula/libomp.html) installation
automatically.

### Windows

Install Visual Studio or Visual Studio Build Tools with the **Desktop
development with C++** workload and its
[CMake tools](https://learn.microsoft.com/en-us/cpp/build/cmake-projects-in-visual-studio).
The project can also use another CMake-compatible compiler that provides
OpenMP.

## Build

The same CMake commands configure and build the project on every platform:

```sh
cmake -S . -B cmake-build -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build --config Release --parallel
```

To compile a single exercise, pass its target name:

```sh
cmake --build cmake-build --config Release --target pi
```

With single-configuration generators, commonly used on Linux and macOS,
executables are created directly under `cmake-build/`. With multi-configuration
generators such as Visual Studio, they are normally under
`cmake-build/Release/`.

## Run

On Linux, macOS, and other Unix-like systems:

```sh
./cmake-build/pi
./cmake-build/merge_sort
./cmake-build/histogram 5 0 10 40
./cmake-build/santa_claus 4 1.0 0.0 0.0 1.0
```

With a Visual Studio Release build on Windows PowerShell:

```powershell
.\cmake-build\Release\pi.exe
.\cmake-build\Release\merge_sort.exe
.\cmake-build\Release\histogram.exe 5 0 10 40
.\cmake-build\Release\santa_claus.exe 4 1.0 0.0 0.0 1.0
```

The executables accept the following input:

| Target | Input |
| --- | --- |
| `pi` | Prompts for the number of Monte Carlo samples and threads. |
| `histogram` | Arguments: `<bins> <minimum> <maximum> <sample_count>`. |
| `merge_sort` | Prompts for the number of values and threads. |
| `perfect_numbers` | Prompts for the upper bound and threads per core. |
| `dining_philosophers` | Prompts for philosophers, iterations, and experiments. Writes `resultados.txt` in the working directory. |
| `dining_philosophers_simple` | Prompts for philosophers, iterations, and experiments. Writes `resultados.txt` in the working directory. |
| `smokers` | Arguments: `<iterations> <A> <TP> <PC> <TC> <EF> <VE>`. Each probability must be in `[0, 1)`. |
| `smokers_variant` | Same arguments as `smokers`. |
| `producer_consumer` | Prompts for consumer and producer counts. Producer `N` reads `archN.txt` from the working directory. |
| `santa_claus` | Arguments: `<threads> <reindeer_probability> <elf_probability> <rest_probability> <departure_probability>`. |

For example:

```sh
./cmake-build/smokers 3 0.9 0.34 0.67 0.99 0.8 0.8
```

## Known Limitations

- The programs preserve their original educational algorithms and
  synchronization approaches; they are not production implementations.
- `merge_sort` assumes an input size and thread count that can be combined in
  equal pairwise stages, such as 32 values with 4 threads.
- Several programs use nondeterministic random input, so output varies between
  executions.
- Some comments and console messages remain in Spanish.

The Santa Claus exercise credits Josue Amador and Ignacio Arroyo, as recorded
in its source file.
