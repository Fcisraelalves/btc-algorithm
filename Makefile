.PHONY: all clean run

all: main encoder decoder avaliador

main: main.c lib/btc/encoder.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/btc/evaluator.c lib/pgm/pgm.c lib/dir/read.c lib/dir/ttime.c lib/btc/encoder.h lib/btc/decoder.h lib/btc/bitstream.h lib/btc/block.h lib/btc/evaluator.h lib/pgm/pgm.h lib/dir/dir.h lib/dir/ttime.h
	gcc main.c lib/btc/encoder.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/btc/evaluator.c lib/pgm/pgm.c lib/dir/read.c lib/dir/ttime.c -o main -lm

encoder: encoder_main.c lib/btc/encoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c lib/btc/encoder.h lib/btc/bitstream.h lib/btc/block.h lib/pgm/pgm.h
	gcc encoder_main.c lib/btc/encoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c -o encoder -lm

decoder: decoder_main.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c lib/btc/decoder.h lib/btc/bitstream.h lib/btc/block.h lib/pgm/pgm.h
	gcc decoder_main.c lib/btc/decoder.c lib/btc/bitstream.c lib/btc/block.c lib/pgm/pgm.c -o decoder -lm

avaliador: avaliador_main.c lib/btc/evaluator.c lib/pgm/pgm.c lib/btc/evaluator.h lib/pgm/pgm.h
	gcc avaliador_main.c lib/btc/evaluator.c lib/pgm/pgm.c -o avaliador -lm

clean:
	rm -f main encoder decoder avaliador *.o

run: main
	./main 2 pgm_images
