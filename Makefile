lab3.exe: main.o queue.o func.o
	gcc main.o queue.o func.o -o lab3.exe

main.o: main.c queue.h func.h
	gcc -c main.c -o main.o

queue.o: queue.c queue.h
	gcc -c queue.c -o queue.o

func.o: func.c func.h
	gcc -c func.c -o func.o