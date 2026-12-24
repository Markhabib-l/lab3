#ifndef QUEUE_H
#define QUEUE_H
#include <stdio.h>
typedef struct Node{
    int data;
    struct Node *next;
}Node;

typedef struct{
    Node *head;
    Node *tail;
}Queue;

int addQueue(Queue *q, int value);
int deQueue(Queue *q);
int printQueue(Queue *q);
void nullQueue(Queue *q);
int freeQueue(Queue *q);
int moveFront(Queue *from, Queue *to);
int printQueueToFile(Queue *q, FILE *file);
#endif