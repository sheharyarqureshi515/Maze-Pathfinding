#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "maze.h"

void clear_screen(void) {
    printf("\033[1;1H\033[2J");
}

//load maze from file into Maze struct
int import_maze(Maze *maze, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Cannot open file: %s\n", filename);
        return 0;
    }

    // Allow 100 cells, a Windows CRLF line ending and the final null byte.
    char line[MAX_MAZE_COLS + 3];
    int row = 0, col = 0;
    //first, count rows and columns
    maze->rows = 0;
    maze->cols = 0;

    while (fgets(line, sizeof(line), fp)) {
        int len = (int)strcspn(line, "\r\n");
        if (len > MAX_MAZE_COLS || row >= MAX_MAZE_ROWS) {
            fprintf(stderr, "Maximum maze size is %d rows by %d columns.\n",
                    MAX_MAZE_ROWS, MAX_MAZE_COLS);
            fclose(fp);
            return 0;
        }
        if (len > maze->cols) maze->cols = len;
        for (col = 0; col < len; col++) {
            maze->data[row][col] = line[col];
        }
        for (; col < MAX_MAZE_COLS; col++) {
            maze->data[row][col] = ' ';
        }
        row++;
    }
    maze->rows = row;
    int valid = !ferror(fp) && row > 0 && maze->cols > 0;
    fclose(fp);
    return valid;
}

//print maze with Lily's current position shown as 'L'
void print_maze(const Maze *maze, int lily_row, int lily_col) {
    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
            if (i == lily_row && j == lily_col)
                printf("L");
            else
                printf("%c", maze->data[i][j]);
        }
        printf("\n");
    }
}

//find a random empty cell for Lily's start
void random_empty_cell(const Maze *maze, int *row, int *col) {
    int tries = 0;
    do {
        *row = rand() % maze->rows;
        *col = rand() % maze->cols;
        tries++;
    } while ((maze->data[*row][*col] != ' ' && (maze->data[*row][*col] < '0' || maze->data[*row][*col] > '9')) && tries < 10000);
    // Fall back to a scan for a very sparse maze.
    if (tries >= 10000) {
        for (int r = 0; r < maze->rows; r++) {
            for (int c = 0; c < maze->cols; c++) {
                char cell = maze->data[r][c];
                if (cell == ' ' || (cell >= '0' && cell <= '9')) {
                    *row = r;
                    *col = c;
                    return;
                }
            }
        }
        *row = *col = -1;
    }
}

//Part 1: Main game loop for manual navigation
void start_manual_navigation(Maze *maze, int start_row, int start_col) {
    int cur_row = start_row, cur_col = start_col;
    int score = 0;
    time_t start_time = time(NULL);

    clear_screen();
    printf("Use WASD keys to move. Collect as many points as possible in 60 seconds!\n");
    print_maze(maze, cur_row, cur_col);

    while (difftime(time(NULL), start_time) < 60.0) {
        char move;
        printf("Enter move (WASD): ");
        if (scanf(" %c", &move) != 1) return;
        if (difftime(time(NULL), start_time) >= 60.0) break;
        int next_row = cur_row, next_col = cur_col;

        if (move == 'W' || move == 'w') next_row--;
        else if (move == 'S' || move == 's') next_row++;
        else if (move == 'A' || move == 'a') next_col--;
        else if (move == 'D' || move == 'd') next_col++;
        else continue;

        //check bounds and wall
        if (next_row >= 0 && next_row < maze->rows &&
            next_col >= 0 && next_col < maze->cols &&
            maze->data[next_row][next_col] != '*') {

            cur_row = next_row;
            cur_col = next_col;

            //collect points
            if (maze->data[cur_row][cur_col] >= '1' && maze->data[cur_row][cur_col] <= '9') {
                score += (maze->data[cur_row][cur_col] - '0');
                maze->data[cur_row][cur_col] = ' '; //remove point after collection
            }
        }

        clear_screen();
        printf("Score: %d | Time left: %lds\n", score, 60 - (long)difftime(time(NULL), start_time));
        print_maze(maze, cur_row, cur_col);
    }
    printf("Time's up! Final score: %d\n", score);
}

int choose_exit(const Maze *maze, int *row, int *col) {
    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
            if ((i == 0 || i == maze->rows-1 || j == 0 || j == maze->cols-1) &&
                (maze->data[i][j] == ' ' || (maze->data[i][j] >= '0' && maze->data[i][j] <= '9'))) {
                *row = i;
                *col = j;
                printf("Chosen exit at (%d, %d)\n", i, j);
                return 1;
            }
        }
    }
    return 0;
}
