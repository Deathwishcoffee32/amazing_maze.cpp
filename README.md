
# aMazing assignment

Let's solve maze problems!

To complete this assignment, you'll need to write several functions.
Each section below describes each of the functions and the problems
can be solved relatively independently.

In all cases, you will be given a maze which uses:

 - '+' to represent walls
 - ' ' to represent empty squares
 - 'S' to mark the starting square

An exit is represented by an empty square (' ') which is located on
the edge of the maze. There may be multiple exits from the maze. In
all cases, you may assume the maze is completely rectangular.

## Build a distance map

Before finding the shortest path, you need to know the BFS distance
from 'S' to every reachable cell. Implement
this function to perform a BFS from the starting square and return a
2D grid of distances:

```c++
vector<vector<int>> buildDistanceMap(vector<string>& theMaze);
```

The returned grid must be the same dimensions as the maze. Each entry
should contain the number of steps from 'S' to that cell, or -1 if
the cell is a wall or is not reachable from 'S'. The starting square
itself should have distance 0. Do not modify the maze.

## Find a solution (any)

**This function is provided for you.** It uses the depth-first search
algorithm we discussed in class to find any path from 'S' to an exit,
and marks the path with 'X'. Study it to understand the maze interface
before implementing your own functions.

```c++
bool solveMazeAny(vector<string>& theMaze);
```

## Find shortest solution

Using `buildDistanceMap`, find the shortest path from 'S' to the
nearest exit and mark it in the maze:

 - call `buildDistanceMap` to get the distance from 'S' to every cell
 - find the exit cell with the smallest distance in the map
 - walk backwards from that exit, at each step moving to a neighbor
   whose distance is exactly current distance minus 1, until you
   reach the start (distance == 0)

```c++
bool solveMazeShortest(vector<string>& theMaze);
```

The function should return true if a solution was found and false
otherwise, and the path should be marked with an 'X' including the
start and finish squares.

## What to turn in:

 - `solver.cpp`

Notes:
 - Do NOT zip the files together
 - Do not include additional files
 - Images must be in `jpg` or `png` format
 - Text files should be text files (not doc, docx, or RTF)

## Rubric

This assignment is worth 100 points:

 - buildDistanceMap-basic test passes: 30 pts
 - buildDistanceMap-unsolveable test passes: 5 pts
 - solveMazeShortest-basic test passes: 20 pts
 - solveMazeShortest-big test passes: 40 pts
 - solveMazeShortest-unsolveable test passes: 5 pts

Functions that only produce the correct result (pass the test) without
actually implementing the algorithm are worth 0 points.

- NOTE: you can earn 5 extra points for providing a well reasoned test of functionality
that is missing from the unit test suite.
