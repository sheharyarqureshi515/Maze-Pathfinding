#ifndef ADT_STACK_H
#define ADT_STACK_H

typedef struct Stack Stack;

//create and free a stack
Stack *initializeStack(int capacity);
void freeStack(Stack *s);

//stack operations
void push(Stack *s, int row, int col);
int pop(Stack *s, int *row, int *col);
int isStackEmpty(Stack *s);

#endif
