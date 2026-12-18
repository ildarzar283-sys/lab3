.PHONY: all clean install uninstall prog

all: app.exe

app.exe: main.o queue.o sort.o
	gcc -Wall -Wextra -std=c11 -g main.o queue.o sort.o -o app.exe

main.o: main.c queue.h sort.h
	gcc -Wall -Wextra -std=c11 -g -c main.c

queue.o: queue.c queue.h
	gcc -Wall -Wextra -std=c11 -g -c queue.c

sort.o: sort.c sort.h queue.h
	gcc -Wall -Wextra -std=c11 -g -c sort.c

prog: app.exe
	./app.exe --work < input.txt > output.txt

install: app.exe
	mkdir -p bin
	cp app.exe bin/app.exe

uninstall:
	rm -rf bin

clean:
	rm -f *.o app.exe history.txt
