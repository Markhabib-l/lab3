#ifndef SORT_H
#define SORT_H
#include "queue.h"
int SortDirectSelection(Queue *q);
int SortHoara(Queue *q);
int partition(Queue *q, Queue *temp, Node *stop);
int quickSort(Queue *q, Queue *temp, Node *stop);
#endif