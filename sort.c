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

int SortHoara(Queue *q){
    int n = 0;
    Node *current = q->head;
    while(current != NULL){
        n += 1;
        current = current->next;
    }
    if(n <= 1){
        return 0;
    }
    int *array = malloc(n * sizeof(int));
    if(array == NULL){
        return 1;
    }
    current = q->head;
    for(int i = 0; i < n; i++){
        *(array + i) = current->data;
        current = current->next;
    }
    quickSort(array, 0 , n - 1);
    current = q->head;
    for(int i = 0; i < n; i++){
        current->data = *(array + i);
        current = current->next;
    }
    free(array);
    return 0;    
}

int partition(int *array, int left, int right){
    int pivot = array[left + (right - left) / 2];
    int i = left;
    int j = right;
    while(1){
        while(array[i] < pivot){
            i++;
        }
        while (array[j]>pivot){
            j--;
        }
        if(i>=j){
            return j;
        }
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        i++;
        j--;
    }
}

void quickSort(int *array, int left, int right){
    if(left >= right){
        return;
    }
    int border = partition(array, left, right);
    quickSort(array, left, border);
    quickSort(array, border + 1, right);
}
