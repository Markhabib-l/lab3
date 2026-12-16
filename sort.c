#include <stdio.h>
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

void appendNode(Node **head, Node **tail, Node *node){
    node->next = NULL;
    if (*head == NULL){
        *head = node;
    }else{
        (*tail)->next = node;
    }
    *tail = node;
}

Node *quickSortList(Node *head, Node **tail){
    if(head == NULL){
        *tail = NULL;
        return NULL;
    }
    if (head->next == NULL){
        *tail = head;
        return head;
    }
    int pivot = head->data;
    Node *lessHead = NULL;
    Node *lessTail = NULL;
    Node *equalHead = NULL;
    Node *equalTail = NULL;
    Node *greaterHead = NULL;
    Node *greaterTail = NULL;
    Node *current = head;
    while(current != NULL){
        Node *next = current->next;
        if(current->data < pivot){
            appendNode(&lessHead, &lessTail, current);
        }
        else if(current->data == pivot){
            appendNode(&equalHead, &equalTail, current);
        }
        else{
            appendNode(&greaterHead, &greaterTail, current);
        }
        current = next;
    }
    lessHead = quickSortList(lessHead, &lessTail);
    greaterHead = quickSortList(greaterHead, &greaterTail);
    Node *resultHead;
    Node *resultTail;
    if(lessHead != NULL){
        resultHead = lessHead;
        resultTail = lessTail;
        resultTail->next = equalHead;
    }else{
        resultHead = equalHead;
    }
    resultTail = equalTail;
    if (greaterHead != NULL){
        resultTail->next = greaterHead;
        resultTail = greaterTail;
    }
    resultTail->next = NULL;
    *tail = resultTail;
    return resultHead;
}

int SortHoara(Queue *q){
    if(q == NULL){
        return 1;
    }
    q->head = quickSortList(q->head, &q->tail);
    return 0;
}