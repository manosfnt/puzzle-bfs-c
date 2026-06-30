# Parking Puzzle Solver using BFS in C

A C implementation of a Breadth-First Search (BFS) algorithm for solving a parking puzzle.

The objective is to remove all cars from the grid using the minimum possible number of moves.

## Problem Representation

Each puzzle state is represented as a grid.

| Symbol | Meaning |
|---|---|
| `-` | Empty cell |
| `|` | Static obstacle |
| `A` | Horizontally moving car |
| `B` | Vertically moving car |

A car exits the grid when it reaches the corresponding boundary.

## Features

- Breadth-First Search for finding the shortest solution
- Detection of repeated states using a hash table
- Dynamic memory allocation with `malloc` and `free`
- Queue-based BFS exploration
- Parent tracking for reconstructing the solution path
- Displays:
  - Minimum number of moves
  - Number of examined states
  - Execution time
  - Step-by-step solution path
- Includes multiple solvable test cases and one unsolvable case

## Project Structure

```text
parking-puzzle-bfs-c/
├── main.c
├── funcs.h
├── structures.h
├── README.md
└──.gitignore
