.PHONY: all lab3

all: lab3

lab3: main.o stack.o sort.o io.o bench.o
	gcc -o lab3.exe main.o stack.o sort.o io.o bench.o

main.o: main.c
	gcc -c main.c -o main.o

stack.o: stack.c
	gcc -c stack.c -o stack.o

sort.o: sort.c
	gcc -c sort.c -o sort.o

io.o: io.c
	gcc -c io.c -o io.o

bench.o: bench.c
	gcc -c bench.c -o bench.o
