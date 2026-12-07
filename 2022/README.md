# Advent of Code 2022

My Advent of Code 2022 solutions, written in JavaScript.

## Directory structure

- `src/solutions/day-X.js` contains the solution for day X.
- `input/day-X.txt` holds the puzzle input.
- `src/main.js` runs the solutions.

## Run a solution

You’ll need Node.js. There are no dependencies to install. Save your puzzle input in `input/day-X.txt` and run the command from this directory.

```sh
node . 1
node . 1 day1/input.txt.test  # Use a sample input
```

## Create a new day

```sh
npm run setup -- 2
```

This creates `src/solutions/day-2.js` with stubs for both parts. It also creates `input/day-2.txt` and `input/day-2.test.txt` if they’re missing.
