#include "queue.h"
#include "file.h"
#include <stdlib.h>
#include <stdio.h>

int writeQueue(Queue *q, char *filename, char *mode){
    FILE *file = fopen(filename, mode);
    if(file == NULL){
        return 1;
    }
    Node *current = q->head;
    while(current!= NULL){
        if(fprintf(file, "%d ", current->data) < 0){
            fclose(file);
            return 1;
        }
        current = current->next;
    }
    if(fprintf(file, "\n") < 0){
        fclose(file);
        return 1;
    }
    if(fclose(file) != 0){
        return 1;
    }
    return 0;
}

int readFile(char *filename){
    FILE *file = fopen(filename, "r");
    if(file == NULL){
        return 1;
    }
    char buffer[100];
    while(fgets(buffer, sizeof(buffer), file) != NULL){
        printf("%s", buffer);
    }
    if (ferror(file)){
        fclose(file);
        return 1;
    }
    if(fclose(file) != 0){
        return 1;
    }
    return 0;
}
