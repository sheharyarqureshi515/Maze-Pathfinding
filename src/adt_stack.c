#include <stdio.h>
#include <stdlib.h>
#include "adt_stack.h"

//stack node for coordinates
typedef struct {
    int row, col;
} Coord;

struct Stack {
    Coord *arr;
    int top;
    int capacity;
};

Stack *initializeStack(int capacity) {
    Stack *s = (Stack *)malloc(sizeof(Stack));
    s->arr = (Coord *)malloc(sizeof(Coord) * capacity);
    s->top = -1;
    s->capacity = capacity;
    return s;
}

void freeStack(Stack *s) {
    free(s->arr);
    free(s);
}

void push(Stack *s, int row, int col) {
    if (s->top == s->capacity - 1) {
        printf("Stack overflow!\n");
        return;
    }
    s->top++;
    s->arr[s->top].row = row;
    s->arr[s->top].col = col;
}

int pop(Stack *s, int *row, int *col) {
    if (s->top < 0)
        return 0; //stack empty
    *row = s->arr[s->top].row;
    *col = s->arr[s->top].col;
    s->top--;
    return 1;
}

int isStackEmpty(Stack *s) {
    return s->top < 0;
}
