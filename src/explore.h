#ifndef EXPLORE_H
#define EXPLORE_H

#include "maze.h"

//for mode selection
typedef enum { BFS, DFS } SearchMode;

//run either BFS or DFS from (start_row, start_col)
//prints the farthest cell and the path length found
void automated_explore(const Maze *maze, int start_row, int start_col, SearchMode mode);

#endif
