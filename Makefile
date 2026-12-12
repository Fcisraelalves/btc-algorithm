.PHONY: all clean run

all: main

main: main.o encoder.o decoder.o evaluator.o pgm.o memory.o dir.o ttime.o
	gcc main.o encoder.o decoder.o evaluator.o pgm.o memory.o dir.o ttime.o -o main -lm

main.o: main.c lib/btc/decoder.h lib/btc/encoder.h lib/btc/evaluator.h lib/dir/dir.h lib/dir/ttime.h
	gcc -c main.c -o main.o

encoder.o: lib/btc/encoder.c lib/btc/encoder.h lib/btc/bitstream.h lib/useful/memory.h
	gcc -c lib/btc/encoder.c -o encoder.o

decoder.o: lib/btc/decoder.c lib/btc/decoder.h lib/btc/bitstream.h lib/pgm/pgm.h
	gcc -c lib/btc/decoder.c -o decoder.o

evaluator.o: lib/btc/evaluator.c lib/btc/evaluator.h lib/pgm/pgm.h
	gcc -c lib/btc/evaluator.c -o evaluator.o

pgm.o: lib/pgm/pgm.c lib/pgm/pgm.h
	gcc -c lib/pgm/pgm.c -o pgm.o

memory.o: lib/useful/memory.c lib/useful/memory.h
	gcc -c lib/useful/memory.c -o memory.o

dir.o: lib/dir/read.c lib/dir/dir.h
	gcc -c lib/dir/read.c -o dir.o

ttime.o: lib/dir/ttime.c lib/dir/ttime.h
	gcc -c lib/dir/ttime.c -o ttime.o

clean:
	rm -f *.o main

run: main
	./main 4 pgm_images
