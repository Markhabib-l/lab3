#include <stdlib.h>
#include "sort.h"
#include "queue.h"

void SortDirectSelection(Queue *q){
    Node *current = q->head;
    while(current != NULL){
        Node *best = current;
        Node *search = current->next;
        while(search != NULL){
            if(search->data < best->data){
                best = search;
            }
            search = search->next;
        }
    int temp = best->data;
    best->data = current->data;
    current->data = temp;
    current = current->next;
    }
}