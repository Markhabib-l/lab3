#include "queue.h"
#include "file.h"
#include <stdlib.h>
#include <stdio.h>

int writeQueue(Queue *q, char *filename, char *mode){
    if(q == NULL || filename == NULL || mode == NULL){
        return 1;
    }
    FILE *file = fopen(filename, mode);
    if(file == NULL){
        return 1;
    }
    if(printQueueToFile(q, file) == 1){
        fclose(file);
        return 1;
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

int readFile(char *filename, Queue *q, Queue *q1, Queue *q2){
    if(q == NULL || q1 == NULL){
        return 1;
    }
    FILE *file = fopen(filename, "r");
    if(file == NULL){
        return 1;
    }
    if(q == NULL || q1 == NULL || q2 == NULL){
        return 1;
    }
    int number;
    int status;
    while((status = fscanf(file, "%d", &number)) == 1){
        if(addQueue(q, number) == 1){
            fclose(file);
            return 1;
        }
        if(addQueue(q1, number) == 1){
            fclose(file);
            return 1;
        }
        if(addQueue(q2, number) == 1){
            fclose(file);
            return 1;
        }
    }
    if(status != EOF || ferror(file)){
        fclose(file);
        return 1;
    }
    if(fclose(file) != 0){
        return 1;
    }
    return 0;
    
}

int showFile(char *filename){
    FILE *file = fopen(filename, "r");
    if(file == NULL){
        return 1;
    }
    int c;
    while((c = fgetc(file)) != EOF){
        if(putchar(c) == EOF){
            fclose(file);
            return 1;
        }
    }
    int error = ferror(file);
    if(fclose(file) != 0 || error != 0){
        return 1;
    }
    return 0;
}