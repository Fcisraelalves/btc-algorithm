.PHONY: all clean run

all: main encoder decoder avaliador

main: main.c lib/btc/encoder.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/btc/evaluator.c lib/pgm/pgm.c lib/dir/read.c lib/dir/ttime.c lib/btc/bitstream.h lib/btc/block.h lib/pgm/pgm.h lib/btc/encoder.h lib/btc/decoder.h lib/btc/evaluator.h lib/dir/dir.h lib/dir/ttime.h
	gcc -O main.c lib/btc/encoder.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/btc/evaluator.c lib/pgm/pgm.c lib/dir/read.c lib/dir/ttime.c -o main -lm

encoder: encoder_main.c lib/btc/encoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c lib/btc/bitstream.h lib/btc/block.h lib/pgm/pgm.h lib/btc/encoder.h
	gcc -O encoder_main.c lib/btc/encoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c -o encoder -lm

decoder: decoder_main.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c lib/btc/bitstream.h lib/btc/block.h lib/pgm/pgm.h lib/btc/decoder.h
	gcc -O decoder_main.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c -o decoder -lm

avaliador: avaliador_main.c lib/btc/evaluator.c lib/pgm/pgm.c lib/btc/bitstream.h lib/btc/block.h lib/pgm/pgm.h lib/btc/evaluator.h
	gcc -O avaliador_main.c lib/btc/evaluator.c lib/pgm/pgm.c -o avaliador -lm

clean:
	rm -f main encoder decoder avaliador *.o

run: main
	./main 2.0 pgm_images
