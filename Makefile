.PHONY: all clean install uninstall bench

all: app.exe

app.exe: main.o queue.o sort.o bench.o
	gcc -Wall -Wextra -std=c11 -g main.o queue.o sort.o bench.o -o app.exe

main.o: main.c queue.h sort.h
	gcc -Wall -Wextra -std=c11 -g -c main.c

queue.o: queue.c queue.h
	gcc -Wall -Wextra -std=c11 -g -c queue.c

sort.o: sort.c sort.h queue.h
	gcc -Wall -Wextra -std=c11 -g -c sort.c

bench.o: bench.c bench.h queue.h sort.h
	gcc -Wall -Wextra -std=c11 -g -c bench.c

bench: app.exe
	./app.exe --bench data/1000.txt data/2000.txt data/5000.txt data/10000.txt data/20000.txt data/50000.txt > bench.csv

install: app.exe
	mkdir -p bin
	cp app.exe bin/app.exe

uninstall:
	rm -rf bin

clean:
	rm -f *.o app.exe history.txt gen.exe bin/
