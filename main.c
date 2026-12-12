#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include <string.h>
#include "queue.h"
#include "func.h"
#include "sort.h"
#include "file.h"

int main(int argc, char *argv[]){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
     if(argc == 3 && strcmp(argv[1], "--file") == 0){
        if(readFile(argv[2]) == 1){
            printf("Ошибка чтения файла!\n");
            return 1;
        }
        return 0;
    }

    if(argc != 1){
        printf("Некорректные аргументы!\n");
        return 1;
    }
    printf("Добро пожаловать!\n");
    while(1){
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
            if(status == 0){
                break;
            }
            if(status == -1){
                freeQueue(&queue);
                freeQueue(&queue1);
            if(ferror(stdin)){
                return 1;
            }
                return 0;
            }
        }
        if(writeQueue(&queue, "result.txt", "w") == 1){
            printf("Произошла ошибка во время записи очереди в файл\n");
            freeQueue(&queue);
            freeQueue(&queue1);
            return 1;
        }
        printf("Исходная очередь: ");
        printQueue(&queue);
        SortDirectSelection(&queue);
        if(writeQueue(&queue, "result.txt", "a") == 1){
            printf("Произошла ошибка во время записи очереди в файл\n");
            freeQueue(&queue);
            freeQueue(&queue1);
            return  1;
        }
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
        while(1){
            printf("Введите 1 для продолжения или 2 для завершения: ");
            int change_restart;
            int change = inputINT(&change_restart);
            if(change == -1){
                if(ferror(stdin)){
                    return 1;
                }
                return 0;
            }
            if(change == 0){
                printf("Необходимо ввести число!\n");
                continue;
            }
            scanf("%*[^\n]");
            scanf("%*1[\n]");
            switch(change_restart){
                case 1:
                    break;
                case 2:
                    printf("До свидания!\n");
                    return 0;
                default:
                    printf("Необходимо ввести число 1 или 2!\n");
                    continue;
            }
            break;
        }
    }
    return 0;
}