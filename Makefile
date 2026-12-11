all: decoder.o encoder.o evaluator.o pgm.o
	gcc decoder.o encoder.o evaluator.o pgm.o main.c -o main

decoder.o: lib/btc/decoder.c lib/btc/decoder.h
	gcc -c lib/btc/decoder.c

encoder.o: lib/btc/encoder.c lib/btc/encoder.h
	gcc -c lib/btc/encoder.c

evaluator.o: lib/btc/evaluator.c lib/btc/evaluator.h
	gcc -c lib/btc/evaluator.c

pgm.o: lib/pgm/pgm.c lib/pgm/pgm.h
	gcc -c lib/pgm/pgm.c

clean:
	rm -f *.o

run:
	./main