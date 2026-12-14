# Advent of Code 2025

My Advent of Code 2025 solutions, written in Rust.

## Directory structure

- `src/bin/day-X.rs` contains the solution for day X.
- `input/day-X.txt` holds the puzzle input, and `input/day-X.sample.txt` holds the optional sample.
- `src/aoclib/` contains shared argument parsing, input handling, and benchmarking.

## Run a solution

You’ll need Rust and Cargo. Save your puzzle input in `input/day-X.txt` and run these commands from this directory.

```sh
cargo run --release --bin day-4
cargo run --release --bin day-4 -- -t  # Use input/day-4.sample.txt
cargo run --release --bin day-4 -- -i path/to/input.txt
```

## Create a new day

Create `src/bin/day-X.rs` with its own `main` and call `aoclib::setup(X)`, replacing `X` with the day number. Save the puzzle input as `input/day-X.txt`. Cargo picks up the new binary automatically.
