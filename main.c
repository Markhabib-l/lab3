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
    nullQueue(&queue);
    printf("Введите очередь целых чисел(ввод осуществляется через пробел до нажатия на кнопку ENTER): ");
    while(1){
        int new_number;
        int status = inputINT(&new_number);
        if(status == 1){
            if(addQueue(&queue, new_number) == 1){
                printf("Ошибка выделения памяти!\n");
                freeQueue(&queue);
                return 1;
            }
        }
        if(status == 0 || status == -1){
        break;
        }
    }
    printQueue(&queue);
    SortDirectSelection(&queue);
    printQueue(&queue);
    freeQueue(&queue);
    return 0;
}