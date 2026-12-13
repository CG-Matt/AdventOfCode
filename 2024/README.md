# Advent of Code 2024

My Advent of Code 2024 solutions, written in C.

## Directory structure

- `src/solutions/day-X.c` contains the solution for day X.
- `input/day-X.txt` holds the puzzle input.
- `src/common/` contains the shared input handling and helpers.
- `build/bin/day-X` is the executable for day X.

## Run a solution

You’ll need GNU Make and GCC. Save your puzzle input in `input/day-X.txt` and run these commands from this directory.

```sh
make build/bin/day-1
./build/bin/day-1
./build/bin/day-1 -i path/to/sample.txt  # Use a sample input
```

Run `make` to build all days, or `make clean` to remove the build output.

## Create a new day

Create `src/solutions/day-X.c` and include `caoclib.h`. In `main`, call `AoCLib_Setup(X, argc, argv)`, replacing `X` with the day number, then read the puzzle input with `AoCLib_ReadInput()`. Free the returned buffer when you’re done with it. Save the puzzle input as `input/day-X.txt`. The Makefile picks up the new solution automatically.
