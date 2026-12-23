.PHONY: all clean

all: lab3.exe

clean:
	del /Q lab3.exe *.o

main.o: main.c stack.h input.h file_io.h sort.h
	gcc -c -o main.o main.c

stack.o: stack.c stack.h
	gcc -c -o stack.o stack.c

input.o: input.c input.h stack.h
	gcc -c -o input.o input.c

file_io.o: file_io.c file_io.h stack.h input.h
	gcc -c -o file_io.o file_io.c

sort.o: sort.c sort.h stack.h
	gcc -c -o sort.o sort.c

lab3.exe: main.o stack.o input.o file_io.o sort.o
	gcc -o lab3.exe main.o stack.o input.o file_io.o sort.o