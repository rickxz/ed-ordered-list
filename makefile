# Herick Victor Rodrigues | SC3038904
CC = gcc
CFLAGS = -Wall -Wextra

all: main_program

main_program: main.o ordered_list.o
	$(CC) $(CFLAGS) -o main_program main.o ordered_list.o

main.o: main.c ordered_list.h
	$(CC) $(CFLAGS) -c -o main.o main.c

ordered_list.o: ordered_list.c ordered_list.h
	$(CC) $(CFLAGS) -c -o ordered_list.o ordered_list.c

clear:
	rm -f main_program *.o
