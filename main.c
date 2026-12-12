#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include "queue.h"
#include "func.h"
#include "sort.h"

int main(void){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    printf("Добро пожаловать!\n");
    Queue queue;
    Queue queue1;
    nullQueue(&queue);
    nullQueue(&queue1);
    printf("Введите очередь целых чисел через пробел: ");
    while(1){
        int new_number;
        int status = inputINT(&new_number);
        if(status == 1){
            if(addQueue(&queue, new_number) == 1 ||
               addQueue(&queue1, new_number) == 1){
                printf("Ошибка выделения памяти!\n");
                freeQueue(&queue);
                freeQueue(&queue1);
                return 1;
            }
        }
        if(status == 0 || status == -1){
            break;
        }
    }
    printf("Исходная очередь: ");
    printQueue(&queue);
    SortDirectSelection(&queue);
    printf("Сортировка прямым выбором: ");
    printQueue(&queue);
    if(SortHoara(&queue1) == 1){
        printf("Ошибка выделения памяти!\n");
        freeQueue(&queue);
        freeQueue(&queue1);
        return 1;
    }
    printf("Сортировка Хоара: ");
    printQueue(&queue1);
    freeQueue(&queue);
    freeQueue(&queue1);
    return 0;
}