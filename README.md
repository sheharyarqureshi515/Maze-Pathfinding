# Maze exploration and pathfinding in C

A terminal game and a comparison of two graph search algorithms. In manual mode, move Lily through the maze to collect points. In automatic mode, the program finds the first open boundary cell and explores the maze twice, using a queue for breadth-first search (BFS) and a stack for depth-first search (DFS).

![BFS follows a 20-move route down the center of the maze. DFS takes a 22-move route around the right side. Both start at row 0, column 4 and end at row 9, column 3.](docs/paths.png)

[Search code](src/explore.c) · [Sample maze](maze.txt) · [Full coordinate paths](docs/example-run.txt) · [Tests](tests/test_maze.py)

## Run it

Start in the folder containing `maze.txt`. On Windows with GCC installed, run these commands in PowerShell.

~~~powershell
gcc -std=c11 -Wall -Wextra -O2 src/main.c src/maze.c src/explore.c src/adt_queue.c src/adt_stack.c -o maze_game.exe
.\maze_game.exe
~~~

On macOS or Linux with Make and a C compiler, run the following command.

~~~sh
make run
~~~

Enter a menu number and press Enter.

| Choice | What happens |
| --- | --- |
| **2** | Run both searches and print each route and its length. |
| **1** | Move with W, A, S and D. Press Enter to submit a move. Each numbered cell adds its value to the score once. |
| **0** | Exit from the main menu. |

Manual mode starts on a random traversable cell and uses a 60-second round. The program checks the clock when you submit input. If the prompt is waiting after time runs out, enter a move to finish the round. Use a terminal that supports ANSI screen clearing.

## Why the routes differ

The sample has 11 rows and 10 columns. Both searches process the 40 cells reachable from the exit at `[0, 4]`. Coordinates start at zero. The distance shown in the output counts moves along the reconstructed path.

| Search | How it chooses the next cell | Destination | Route length |
| --- | --- | --- | ---: |
| BFS | Oldest pending cell, using a circular queue | [9, 3] | 20 moves |
| DFS | Newest pending cell, using a stack | [9, 3] | 22 moves |

BFS explores cells in order of increasing distance. Since each move costs one step, it finds the shortest route to each reachable cell and selects the most distant one.

DFS follows the most recently discovered branch. It selects the deepest cell in its search tree, which depends on neighbor order. On another map, it can select a different destination from BFS.

Both searches record the previous cell at discovery time. Following those links backward and reversing the sequence gives the printed route. Each search uses time and memory proportional to the number of grid cells.

## Try a different maze

Edit [maze.txt](maze.txt) using up to 100 rows and 100 columns. An asterisk marks a wall. Spaces and digits are walkable. Digits 1 through 9 award points in manual mode. The search treats all open cells equally.

The loader pads short rows with spaces, so use explicit walls to close off a corridor. It accepts both Windows and Unix line endings. The first walkable edge cell in row-major order becomes the starting point for both searches.

## Source guide

- [main.c](src/main.c) handles the menu and starts each mode.
- [maze.c](src/maze.c) reads the map, checks movement and updates the score.
- [explore.c](src/explore.c) tracks discovered cells, distances and routes.
- [adt_queue.c](src/adt_queue.c) and [adt_stack.c](src/adt_stack.c) store pending coordinates.

## Verification

After building, run `make test` or `py -m unittest discover -s tests -v` on Windows. Only the tests require Python 3.8 or later. Seven tests cover line endings, valid routes, shortest distances, single-cell and enclosed maps, size limits, scoring and input handling.

## Background

Two-person course project for ESE 124 at Stony Brook University, Fall 2025. This portfolio version preserves the original search order and data structures, fixes cross-platform line endings, checks map dimensions and adds automated tests.
