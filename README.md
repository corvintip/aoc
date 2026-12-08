# aoc

## Description
Contains source code for solving AoC challanges.

## Building & Running

You can build the programs for *everything* by running `make`. If you want to build the programs for a particular year, you can run `make <year>` (e.g. `make 2026`). You can also target the programs for a chosen day & year by running `make <year>/day<day_num>` (e.g `make 2026/day1`).

Run a program by executing `./bin/<year>/day<day_num>/<program_name>`. For example: `./bin/2026/day1/1`. The program will print the usage and exit if it requires additional input. Re-run the program with the required input.

You can additionally clean-up any build artifacts by running `make clean`.
