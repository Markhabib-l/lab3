#include "queue.h"
#include <stdio.h>
#include <stdlib.h>


void nullQueue(Queue *q){
    q->head = NULL;
    q->tail = NULL;
}

int addQueue(Queue *q, int value){
    Node *new_node = malloc(sizeof(Node));
    if(new_node == NULL){
        return 1;
    }
    new_node->data = value;
    new_node->next = NULL;
    if(q->head == NULL){
        q->head = new_node;
        q->tail = new_node;
    }else{
        q->tail->next = new_node;
        q->tail = new_node;
    }
    return 0;
}

int deQueue(Queue *q){
    if(q->head == NULL){
        return 1;
    }
    Node *temp = q->head;
    q->head = q->head->next;
    free(temp);
    if(q->head == NULL){
        q->tail = NULL;
    }
    return 0;
}

int printQueue(Queue *q){
    Node *current = q->head;
    if(current == NULL){
        return 1;
    }
    while(current->next != NULL){
        printf("%d ", current->data);
        current = current->next;
    }
    printf("%d", current->data);
    printf("\n");
    return 0;
}

int freeQueue(Queue *q){
    Node *current = q->head;
    if(current == NULL){
        return 1;
    }
    while(current->next != NULL){
        Node *temp = current->next;
        free(current);
        current = temp;
    }
    free(current);
    nullQueue(q);
    return 0;
}

