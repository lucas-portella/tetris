CC=gcc
FLAGS=-Wall -Wextra

all: main.o tetris.o
	$(CC) $(FLAGS) main.o tetris.o -o tetris

main.o: main.c
	$(CC) $(FLAGS) -c main.c

tetris.o: tetris.h tetris.c
	$(CC) $(FLAGS) -c tetris.c

clean:
	rm -f *.o

purge: clean
	rm -f tetris
