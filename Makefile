.PHONY: all clean
all: lab3
clean:
	rm -f lab3 *.o
main.o: main.c
	gcc -c -o main.o main.c
lab3: main.o
	gcc -o lab3 main.o