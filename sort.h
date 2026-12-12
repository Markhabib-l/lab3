#ifndef SORT_H
#define SORT_H
#include "queue.h"
void SortDirectSelection(Queue *q);
int SortHoara(Queue *q);
int partition(int *array, int left, int right);
void quickSort(int *array, int left, int right);
#endif