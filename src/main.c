#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "maze.h"
#include "explore.h"

void print_menu(void) {
    printf("=== Maze Exploration Adventure ===\n");
    printf("1. Manual Maze Navigation (Part 1)\n");
    printf("2. Automated Exploration (BFS/DFS, Part 2)\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

int main(void) {
    int choice;
    const char *maze_filename = "maze.txt";

    srand(time(NULL)); //random starting position

    while (1) {
        print_menu();
        int read = scanf("%d", &choice);
        if (read == EOF) break;
        if (read != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Enter 0, 1 or 2.\n");
            continue;
        }

        if (choice == 0) {
            printf("Exiting program.\n");
            break;
        }

        //allocate and import maze
        Maze maze;
        if (!import_maze(&maze, maze_filename)) {
            printf("Failed to load maze from %s.\n", maze_filename);
            continue;
        }

        if (choice == 1) {
            printf("Starting manual navigation mode...\n");
            //find a random empty start position for Lily
            int start_row, start_col;
            random_empty_cell(&maze, &start_row, &start_col);
            if (start_row < 0) {
                printf("No open cell found.\n");
                continue;
            }

            //clear screen and show maze
            clear_screen();
            printf("Maze Loaded:\n\n");
            print_maze(&maze, start_row, start_col);

            start_manual_navigation(&maze, start_row, start_col);

        } else if (choice == 2) {
            printf("Starting automated exploration mode...\n");

            int exit_row, exit_col;
            if (!choose_exit(&maze, &exit_row, &exit_col)) {
                printf("No exit found. Please check your maze.\n");
                continue;
            }

            //run BFS and DFS
            printf("\n-- BFS Exploration --\n");
            automated_explore(&maze, exit_row, exit_col, BFS);

            printf("\n-- DFS Exploration --\n");
            automated_explore(&maze, exit_row, exit_col, DFS);

        } else {
            printf("Invalid choice. Try again.\n");
        }

    }

    return 0;
}
