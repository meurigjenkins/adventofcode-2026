# Advent of Code 2026

## Usage

Puzzle inputs should be provided as an `input.txt` file in the directory for the corresponding puzzle, e.g. `day-01/input.txt`.

### Build and Run

```sh
make run DAY=<DAY>
```

Builds and runs the code for the day provided. Compiled builds are stored in the `build/` directory at the root of the repo.

For example, the puzzle for day 5 will be run with:

```sh
make run DAY=05
```

### Clean-up

```sh
make clean
```

Clears up compiled builds by deleting the `build/` directory.
