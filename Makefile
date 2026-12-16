.PHONY: all clean

all: lab3

lab3: main.o stack.o sort.o io.o bench.o
	gcc -o lab3.exe main.o stack.o sort.o io.o bench.o

main.o: main.c stack.h sort.h io.h bench.h
	gcc -O2 -c main.c

stack.o: stack.c stack.h
	gcc -O2 -c stack.c

sort.o: sort.c sort.h
	gcc -O2 -c sort.c

io.o: io.c io.h
	gcc -O2 -c io.c

bench.o: bench.c bench.h
	gcc -O2 -c bench.c

clean:
	rm -rf *.o *.exe data.txt results.csv graph.png tests
