#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "explore.h"
#include "adt_queue.h"
#include "adt_stack.h"

//direction vectors: up, down, left, right
const int dr[] = {-1, 1, 0, 0};
const int dc[] = {0, 0, -1, 1};

//helper to check if a cell is in bounds and empty
static int is_empty_cell(const Maze *maze, int r, int c, int **visited) {
    if (r < 0 || r >= maze->rows || c < 0 || c >= maze->cols) return 0;
    char val = maze->data[r][c];
    if (val == '*') return 0;
    if (visited[r][c]) return 0;
    return 1;
}

//prints the path from exit to farthest cell, given the prev array
static void print_path(int **prev_row, int **prev_col, int start_row, int start_col, int far_row, int far_col) {
    //reconstruct path by backtracking
    int path_row[MAX_MAZE_ROWS * MAX_MAZE_COLS];
    int path_col[MAX_MAZE_ROWS * MAX_MAZE_COLS];
    int len = 0, r = far_row, c = far_col;
    while (!(r == start_row && c == start_col)) {
        path_row[len] = r;
        path_col[len] = c;
        int pr = prev_row[r][c], pc = prev_col[r][c];
        r = pr; c = pc;
        len++;
    }
    path_row[len] = start_row;
    path_col[len] = start_col;
    len++;

    printf("Path: ");
    for (int i = len-1; i >= 0; i--) {
        printf("[%d,%d]%s", path_row[i], path_col[i], (i>0?", ":"\n"));
    }
}

void automated_explore(const Maze *maze, int start_row, int start_col, SearchMode mode) {
    int rows = maze->rows, cols = maze->cols;
    //visited and prev arrays
    int **visited = malloc(rows * sizeof(int*));
    int **dist = malloc(rows * sizeof(int*));
    int **prev_row = malloc(rows * sizeof(int*));
    int **prev_col = malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        visited[i] = calloc(cols, sizeof(int));
        dist[i] = calloc(cols, sizeof(int));
        prev_row[i] = malloc(cols * sizeof(int));
        prev_col[i] = malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            prev_row[i][j] = -1;
            prev_col[i][j] = -1;
        }
    }

    int far_row = start_row, far_col = start_col, max_dist = 0;

    if (mode == BFS) {
        //BFS: use a queue
        Queue *q = initializeQueue(rows * cols);
        enqueue(q, start_row, start_col);
        visited[start_row][start_col] = 1;
        dist[start_row][start_col] = 0;

        while (!isQueueEmpty(q)) {
            int r, c;
            dequeue(q, &r, &c);

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (is_empty_cell(maze, nr, nc, visited)) {
                    visited[nr][nc] = 1;
                    dist[nr][nc] = dist[r][c] + 1;
                    prev_row[nr][nc] = r;
                    prev_col[nr][nc] = c;
                    enqueue(q, nr, nc);
                    if (dist[nr][nc] > max_dist) {
                        max_dist = dist[nr][nc];
                        far_row = nr; far_col = nc;
                    }
                }
            }
        }
        freeQueue(q);
    } else {
        //DFS: use a stack
        Stack *s = initializeStack(rows * cols);
        push(s, start_row, start_col);
        visited[start_row][start_col] = 1;
        dist[start_row][start_col] = 0;

        while (!isStackEmpty(s)) {
            int r, c;
            pop(s, &r, &c);

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (is_empty_cell(maze, nr, nc, visited)) {
                    visited[nr][nc] = 1;
                    dist[nr][nc] = dist[r][c] + 1;
                    prev_row[nr][nc] = r;
                    prev_col[nr][nc] = c;
                    push(s, nr, nc);
                    if (dist[nr][nc] > max_dist) {
                        max_dist = dist[nr][nc];
                        far_row = nr; far_col = nc;
                    }
                }
            }
        }
        freeStack(s);
    }

    // DFS depth depends on discovery order and can exceed shortest distance.
    printf("%s: [%d, %d]\n", mode == BFS ? "Farthest reachable cell" :
           "Deepest cell in the DFS tree", far_row, far_col);
    printf("Distance (steps): %d\n", max_dist);
    print_path(prev_row, prev_col, start_row, start_col, far_row, far_col);

    //cleanup
    for (int i = 0; i < rows; i++) {
        free(visited[i]); free(dist[i]);
        free(prev_row[i]); free(prev_col[i]);
    }
    free(visited); free(dist);
    free(prev_row); free(prev_col);
}
