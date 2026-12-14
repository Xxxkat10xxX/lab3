all: lab3.exe

lab3.exe: main.o stack.o sort.o io.o
	gcc -o lab3.exe main.o stack.o sort.o io.o

main.o: main.c stack.h sort.h io.h
	gcc -Wall -c main.c

stack.o: stack.c stack.h
	gcc -Wall -c stack.c

sort.o: sort.c sort.h stack.h
	gcc -Wall -c sort.c

io.o: io.c io.h stack.h
	gcc -Wall -c io.c
