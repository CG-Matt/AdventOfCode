# Advent of Code 2023

My Advent of Code 2023 solutions, written in C++.

## Directory structure

- `src/solutions/day-X.cpp` contains the solution for day X.
- `input/day-X.txt` holds the puzzle input.
- `src/common/` contains the shared input handling and helpers.
- `build/bin/day-X` is the executable for day X.

## Run a solution

You’ll need GNU Make and `g++` with C++17 support. Save your puzzle input in `input/day-X.txt` and run these commands from this directory.

```sh
make build/bin/day-1
./build/bin/day-1
./build/bin/day-1 -i path/to/sample.txt  # Use a sample input
```

Run `make` to build all days, or `make clean` to remove the build output.

## Create a new day

Create `src/solutions/day-X.cpp`, include `aoclib.hpp`, and call `AoCLib::Setup(X, argc, argv)` in `main`, replacing `X` with the day number. Save the puzzle input as `input/day-X.txt`. The Makefile picks up the new solution automatically.
