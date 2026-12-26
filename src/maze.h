#ifndef MAZE_H
#define MAZE_H

//maximum maze dimensions
#define MAX_MAZE_ROWS 100
#define MAX_MAZE_COLS 100

//maze structure
typedef struct {
    int rows;
    int cols;
    char data[MAX_MAZE_ROWS][MAX_MAZE_COLS];
} Maze;

/* =====================
   FUNCTION PROTOTYPES
   ===================== */

void clear_screen(void);

//loads maze from a file into Maze struct
int import_maze(Maze *maze, const char *filename);

//prints maze with Lily shown at (lily_row, lily_col)
void print_maze(const Maze *maze, int lily_row, int lily_col);

//picks a random empty cell for Lily to start
void random_empty_cell(const Maze *maze, int *row, int *col);

//Part 1 navigation game loop (uses WASD)
void start_manual_navigation(Maze *maze, int start_row, int start_col);

//selects an exit cell
//returns 1 if successful, 0 if no exit found
int choose_exit(const Maze *maze, int *row, int *col);

#endif
