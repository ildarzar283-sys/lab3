CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

all: app.exe

app.exe: main.o queue.o
	@$(CC) $(CFLAGS) main.o queue.o -o app.exe

main.o: main.c queue.h
	@$(CC) $(CFLAGS) -c main.c

queue.o: queue.c queue.h
	@$(CC) $(CFLAGS) -c queue.c

clean:
	@rm -f *.o app.exe

.PHONY: all clean