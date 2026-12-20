#include <stdio.h>
#include "sort.h"
#include "queue.h"

int SortDirectSelection(Queue *q){
    if(q->head == NULL){
        return 1;
    }
    Queue temp;
    nullQueue(&temp);
    int sorted = 0;
    while(1){
        for(int i = 0; i < sorted; i++){
            moveFront(q, &temp);
        }
        if(q->head == NULL){
            while(temp.head != NULL){
                moveFront(&temp, q);
            }
            return 0;
        }
        int min = q->head->data;
        while(q->head != NULL){
            if(q->head->data < min){
                min = q->head->data;
            }
            moveFront(q, &temp);
        }
        for(int i = 0; i < sorted; i++){
            moveFront(&temp, q);
        }
        while(temp.head->data != min){
            moveFront(&temp, &temp);
        }
        while(temp.head != NULL){
            moveFront(&temp, q);
        }
        sorted++;
    }
}

int partition(Queue *q, Queue *temp, Node *stop){
    if(q->head == NULL){
        return 1;
    }
    Node *pivot = q->head;
    int pivotValue = q->head->data;
    moveFront(q, q);
    while(q->head != pivot && q->head != stop){
        if(q->head->data >= pivotValue){
            moveFront(q, q);
        }else{
            moveFront(q, temp);
        }
    }
    while(q->head != pivot){
        moveFront(q, q);
    }
    if(temp->head != NULL){
    Node *first = temp->head;
    while(temp->head != NULL){
        moveFront(temp, q);
    }
    while(q->head != first){
        moveFront(q, q);
    }
    }
    return 0;
}

int quickSort(Queue *q, Queue *temp, Node *stop){
    if(q->head == NULL || q->head == stop){
        return 0;
    }
    Node *pivot = q->head;
    partition(q, temp, stop);
    quickSort(q, temp, pivot);
    Node *first = q->head;
    while(q->head != pivot){
        moveFront(q, q);
    }
    moveFront(q, q);
    if(stop == NULL){
        stop = first;
    }
    quickSort(q, temp, stop);
    while(q->head != first){
        moveFront(q, q);
    }
    return 0;
}

int SortHoara(Queue *q){
    if(q == NULL){
        return 1;
    }
    Queue temp;
    nullQueue(&temp);
    return quickSort(q, &temp, NULL);
}