.PHONY: all clean run

all: main encoder decoder avaliador

main: main.o lib/btc/encoder.o lib/btc/decoder.o lib/btc/bitstream.o lib/btc/block.o lib/btc/evaluator.o lib/pgm/pgm.o lib/dir/read.o lib/dir/ttime.o
	gcc main.o lib/btc/encoder.o lib/btc/decoder.o lib/btc/bitstream.o lib/btc/block.o lib/btc/evaluator.o lib/pgm/pgm.o lib/dir/read.o lib/dir/ttime.o -o main -lm

encoder: encoder_main.o lib/btc/encoder.o lib/btc/bitstream.o lib/btc/block.o lib/pgm/pgm.o
	gcc encoder_main.o lib/btc/encoder.o lib/btc/bitstream.o lib/btc/block.o lib/pgm/pgm.o -o encoder -lm

decoder: decoder_main.o lib/btc/decoder.o lib/btc/bitstream.o lib/btc/block.o lib/pgm/pgm.o
	gcc decoder_main.o lib/btc/decoder.o lib/btc/bitstream.o lib/btc/block.o lib/pgm/pgm.o -o decoder -lm

avaliador: avaliador_main.o lib/btc/evaluator.o lib/pgm/pgm.o
	gcc avaliador_main.o lib/btc/evaluator.o lib/pgm/pgm.o -o avaliador -lm

main.o: main.c lib/btc/decoder.h lib/btc/encoder.h lib/btc/evaluator.h lib/btc/bitstream.h lib/dir/dir.h lib/dir/ttime.h lib/pgm/pgm.h
	gcc -c main.c -o main.o

encoder_main.o: encoder_main.c lib/btc/bitstream.h lib/btc/encoder.h lib/pgm/pgm.h
	gcc -c encoder_main.c -o encoder_main.o

decoder_main.o: decoder_main.c lib/btc/decoder.h lib/pgm/pgm.h
	gcc -c decoder_main.c -o decoder_main.o

avaliador_main.o: avaliador_main.c lib/btc/evaluator.h lib/pgm/pgm.h
	gcc -c avaliador_main.c -o avaliador_main.o

lib/btc/encoder.o: lib/btc/encoder.c lib/btc/encoder.h lib/btc/block.h lib/btc/bitstream.h
	gcc -c lib/btc/encoder.c -o lib/btc/encoder.o

lib/btc/decoder.o: lib/btc/decoder.c lib/btc/decoder.h lib/btc/block.h lib/btc/bitstream.h lib/pgm/pgm.h
	gcc -c lib/btc/decoder.c -o lib/btc/decoder.o

lib/btc/block.o: lib/btc/block.c lib/btc/block.h lib/btc/bitstream.h
	gcc -c lib/btc/block.c -o lib/btc/block.o

lib/btc/bitstream.o: lib/btc/bitstream.c lib/btc/bitstream.h
	gcc -c lib/btc/bitstream.c -o lib/btc/bitstream.o

lib/btc/evaluator.o: lib/btc/evaluator.c lib/btc/evaluator.h lib/pgm/pgm.h
	gcc -c lib/btc/evaluator.c -o lib/btc/evaluator.o

lib/pgm/pgm.o: lib/pgm/pgm.c lib/pgm/pgm.h
	gcc -c lib/pgm/pgm.c -o lib/pgm/pgm.o

lib/dir/read.o: lib/dir/read.c lib/dir/dir.h
	gcc -c lib/dir/read.c -o lib/dir/read.o

lib/dir/ttime.o: lib/dir/ttime.c lib/dir/ttime.h
	gcc -c lib/dir/ttime.c -o lib/dir/ttime.o

clean:
	rm -f main encoder decoder avaliador main.o encoder_main.o decoder_main.o avaliador_main.o lib/btc/*.o lib/pgm/*.o lib/dir/*.o

run: main
	./main 2 pgm_images
