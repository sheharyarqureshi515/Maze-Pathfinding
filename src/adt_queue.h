#ifndef ADT_QUEUE_H
#define ADT_QUEUE_H

//forward declaration
typedef struct Queue Queue;

/* ============================
        FUNCTION PROTOTYPES
   ============================ */

//create a queue with a given capacity
Queue *initializeQueue(int capacity);

//add a coordinate to the queue
void enqueue(Queue *q, int row, int col);

//remove a coordinate from the queue
//returns 1 if successful, 0 if the queue is empty
int dequeue(Queue *q, int *row, int *col);

//check if queue is empty
int isQueueEmpty(Queue *q);

//free the queue and its memory
void freeQueue(Queue *q);

#endif
