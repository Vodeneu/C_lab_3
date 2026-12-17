.PHONY: all clean

all: lab3

clean:
	del /Q lab3.exe *.o

main.o: main.c stack.h input.h
	gcc -c -o main.o main.c

stack.o: stack.c stack.h
	gcc -c -o stack.o stack.c

input.o: input.c input.h
	gcc -c -o input.o input.c

lab3: main.o stack.o input.o
	gcc -o lab3 main.o stack.o input.o