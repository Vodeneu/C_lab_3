.PHONY: all clean
all: lab3
clean:
	del /Q lab3.exe *.o
main.o: main.c stack.h
	gcc -c -o main.o main.c
stack.o: stack.c stack.h
	gcc -c -o stack.o stack.c
lab3: main.o stack.o
	gcc -o lab3 main.o stack.o