
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include <string.h>
#include "queue.h"
#include "func.h"
#include "sort.h"
#include "file.h"
#include <time.h>

void printHelp(void){
    printf("Использование программы:\n");
    printf("lab3.exe - ручной ввод чисел\n");
    printf("lab3.exe --file result.txt - просмотр результата\n");
    printf("lab3.exe --input test1000.txt - сортировка из файла\n");
    printf("lab3.exe --help - справка\n");
}

int main(int argc, char *argv[]){
    if(argc == 2 && strcmp(argv[1], "--help") == 0){
        printHelp();
        return 0;
    }

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int fileMode = 0;
    if(argc == 3 && strcmp(argv[1], "--file") == 0){
        if(showFile(argv[2]) != 0){
            printf("Ошибка вывода файла!\n");
            return 1;
        }
        return 0;
    }
    if(argc == 3 && strcmp(argv[1], "--input") == 0){
        fileMode = 1;
    }else if(argc != 1){
        printf("Некорректные аргументы!\n");
        printHelp();
        return 1;
    }
    printf("Добро пожаловать!\n");
    while(1){
        Queue queue;
        Queue queue1;
        Queue queue2;
        nullQueue(&queue);
        nullQueue(&queue1);
        nullQueue(&queue2);
        if(fileMode == 1){
            if(readFile(argv[2], &queue, &queue1, &queue2) == 1){
                printf("Ошибка чтения файла или выделения памяти!\n");
                freeQueue(&queue);
                freeQueue(&queue1);
                freeQueue(&queue2);
                return 1;
            }
        }
        else{
            printf("Введите очередь целых чисел через пробел: ");
            while(1){
                int new_number;
                int status = inputINT(&new_number);
                if(status == 1){
                    if(addQueue(&queue, new_number) == 1 ||
                        addQueue(&queue1, new_number) == 1 ||
                        addQueue(&queue2, new_number) == 1){
                            printf("Ошибка выделения памяти!\n");
                            freeQueue(&queue);
                            freeQueue(&queue1);
                            freeQueue(&queue2);
                            return 1;
}
                }
                if(status == 0){
                    break;
                }
                if(status == -1){
                    freeQueue(&queue);
                    freeQueue(&queue1);
                    freeQueue(&queue2);
                    if(ferror(stdin)){
                        return 1;
                    }
                    return 0;
                }
            }
        }
        if(queue.head == NULL){
            printf("Необходимо ввести хотя бы одно число!\n");
            freeQueue(&queue);
            freeQueue(&queue1);
            freeQueue(&queue2);
            if(fileMode == 1){
                return 1;
            }
            continue;
        }
        if(writeQueue(&queue, "result.txt", "w") == 1){
            printf("Произошла ошибка во время записи очереди в файл\n");
            freeQueue(&queue);
            freeQueue(&queue1);
            freeQueue(&queue2);
            return 1;
        }
        printf("Исходная очередь: ");
        printQueue(&queue);
        clock_t start = clock();
        SortDirectSelection(&queue);
        clock_t end = clock();
        if(writeQueue(&queue, "result.txt", "a") == 1){
            printf("Произошла ошибка во время записи очереди в файл\n");
            freeQueue(&queue);
            freeQueue(&queue1);
            freeQueue(&queue2);
            return 1;
        }
        printf("Сортировка прямым выбором: ");
        printQueue(&queue);
        double timeSelection = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Время сортировки прямым выбором: %.6f сек\n", timeSelection);
        clock_t start1 = clock();
        if(SortHoara(&queue1) == 1){
            printf("Ошибка сортировки!\n");
            freeQueue(&queue);
            freeQueue(&queue1);
            freeQueue(&queue2);
            return 1;
        }
        clock_t end1 = clock();
        printf("Сортировка Хоара: ");
        printQueue(&queue1);
        double timeHoara = (double)(end1 - start1) / CLOCKS_PER_SEC;
        printf("Время сортировки методом Хоара: %.6f сек\n", timeHoara);
        clock_t start2 = clock();
        if(SortHoaraFast(&queue2) == 1){
            printf("Ошибка сортировки!\n");
            freeQueue(&queue);
            freeQueue(&queue1);
            freeQueue(&queue2);
            return 1;
        }
        clock_t end2 = clock();
        printf("Сортировка Хоара с тремя очередями: ");
        printQueue(&queue2);
        double timeHoaraFast = (double)(end2 - start2) / CLOCKS_PER_SEC;
        printf("Время сортировки Хоара с тремя очередями: %.6f сек\n", timeHoaraFast);
        freeQueue(&queue);
        freeQueue(&queue1);
        freeQueue(&queue2);
        if(fileMode == 1){
            return 0;
        }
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
