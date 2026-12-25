.PHONY: all lab3

all: lab3

lab3: main.o stack.o sort.o io.o benchmark.o
	gcc -o lab3.exe main.o stack.o sort.o io.o benchmark.o

main.o: main.c
	gcc -c main.c -o main.o

stack.o: stack.c
	gcc -c stack.c -o stack.o

sort.o: sort.c
	gcc -c sort.c -o sort.o

io.o: io.c
	gcc -c io.c -o io.o

benchmark.o: benchmark.c
	gcc -c benchmark.c -o benchmark.o
