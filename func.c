#include "func.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

int inputINT(int *number) {
    char input[100];
    char extra[2];
    char *end;
    long value;
    while (1) {
        scanf("%*[ \t\r]");
        int status = scanf("%99[^ \t\r\n]", input);
        if (status == EOF) {
            return -1;
        }
        if (status == 0) {
            scanf("%*1[\n]");
            return 0;
        }
        if (scanf("%1[^ \t\r\n]", extra) == 1) {
            scanf("%*[^ \t\r\n]");
            printf("Слишком длинное число!\n");
            continue;
        }
        errno = 0;
        value = strtol(input, &end, 10);
        if (end == input || *end != '\0' ||
            errno == ERANGE ||
            value > INT_MAX || value < INT_MIN) {
            printf("Некорректное число!\n");
            continue;
        }
        *number = (int)value;
        return 1;
    }
}

void printHelp(void){
    printf("Использование программы:\n");
    printf("lab3.exe - ручной ввод чисел\n");
    printf("lab3.exe --file result.txt - просмотр результата\n");
    printf("lab3.exe --input test1000.txt - сортировка из файла\n");
    printf("lab3.exe --help - справка\n");
}
