lab3.exe: main.o queue.o func.o sort.o
	gcc main.o queue.o func.o sort.o -o lab3.exe

main.o: main.c queue.h func.h sort.h
	gcc -c main.c -o main.o

queue.o: queue.c queue.h
	gcc -c queue.c -o queue.o

func.o: func.c func.h
	gcc -c func.c -o func.o

sort.o: sort.c sort.h queue.h
	gcc -c sort.c -o sort.o