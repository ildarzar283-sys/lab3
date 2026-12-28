.PHONY: all run clean benchmark

all: app.exe

run: app.exe
	.\app
app.exe: main.o queue.o sort.o benchmark.o
	gcc -Wall -Wextra -std=c11 -g main.o queue.o sort.o benchmark.o -o app.exe

main.o: main.c queue.h sort.h benchmark.h
	gcc -Wall -Wextra -std=c11 -g -c main.c

queue.o: queue.c queue.h
	gcc -Wall -Wextra -std=c11 -g -c queue.c

sort.o: sort.c sort.h queue.h
	gcc -Wall -Wextra -std=c11 -g -c sort.c

benchmark.o: benchmark.c benchmark.h queue.h sort.h
	gcc -Wall -Wextra -std=c11 -g -c benchmark.c

benchmark: app.exe
	./app.exe --benchmark data/1000.txt data/2000.txt data/5000.txt data/10000.txt data/20000.txt data/50000.txt > benchmark.csv

clean:
	rm -f *.o app.exe history.txt gen.exe
