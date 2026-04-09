.PHONY: all clean
CC = gcc
LD = gcc
CFLAGS = -Wall -Wextra -fPIC
LDFLAGS = -rdynamic

all: printrandom

printrandom: main.o linear.o mt.o mtwister.o
	$(LD) $(LDFLAGS) main.o linear.o mt.o mtwister.o -o printrandom

main.o: main.c random_source.h
	$(CC) $(CFLAGS) -c main.c -o main.o

linear.o: linear.c random_source.h
	$(CC) $(CFLAGS) -c linear.c -o linear.o

mt.o: mt.c random_source.h mtwister.h
	$(CC) $(CFLAGS) -c mt.c -o mt.o

mtwister.o: mtwister.c mtwister.h
	$(CC) $(CFLAGS) -c mtwister.c -o mtwister.o

clean:
	rm -f *.o printrandom
