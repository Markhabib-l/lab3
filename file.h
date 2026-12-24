#ifndef FILE_H
#define FILE_H
#include "queue.h"
int writeQueue(Queue *q, char *filename, char *mode);
int readFile(char *filename, Queue *q, Queue *q1, Queue *q2);
int showFile(char *filename);
#endif