CFLAGS = -Wall -Wextra -Werror -g -O0 -std=c11

cli-calc: main.o parser.o tokenarr.o
	gcc $(CFLAGS) -o cli-calc main.o parser.o tokenarr.o

main.o: main.c parser.h tokenarr.h
	gcc $(CFLAGS) -c main.c -o main.o

parser.o: parser.c parser.h tokenarr.h
	gcc $(CFLAGS) -c parser.c -o parser.o

tokenarr.o: tokenarr.c tokenarr.h
	gcc $(CFLAGS) -c tokenarr.c -o tokenarr.o

clean:
	rm -f main.o parser.o tokenarr.o cli-calc

.PHONY: clean
