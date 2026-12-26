#include <stdio.h>
#include <stdlib.h>
#include "adt_queue.h"

//queue node for coordinates
typedef struct {
    int row, col;
} Coord;

struct Queue {
    Coord *arr;
    int front, rear, size, capacity;
};

//create and initialize a queue with a fixed capacity
Queue *initializeQueue(int capacity) {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->arr = (Coord *)malloc(sizeof(Coord) * capacity);
    q->front = q->rear = 0;
    q->size = 0;
    q->capacity = capacity;
    return q;
}

//check if the queue is empty
int isQueueEmpty(Queue *q) {
    return q->size == 0;
}

//enqueue a coordinate
void enqueue(Queue *q, int row, int col) {
    if (q->size == q->capacity) {
        printf("Queue overflow!\n");
        return;
    }
    q->arr[q->rear].row = row;
    q->arr[q->rear].col = col;
    q->rear = (q->rear + 1) % q->capacity;
    q->size++;
}

//dequeue a coordinate (return via pointer arguments)
int dequeue(Queue *q, int *row, int *col) {
    if (isQueueEmpty(q)) return 0;
    *row = q->arr[q->front].row;
    *col = q->arr[q->front].col;
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    return 1;
}

//free the queue
void freeQueue(Queue *q) {
    free(q->arr);
    free(q);
}
