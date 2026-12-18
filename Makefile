CC = gcc
LDLIBS = -lm

.PHONY: all clean run

all: main encoder decoder avaliador

MAIN_OBJS = main.o lib/btc/encoder.o lib/btc/decoder.o lib/btc/bitstream.o lib/btc/block.o lib/btc/evaluator.o lib/pgm/pgm.o lib/dir/read.o lib/dir/ttime.o

ENCODER_OBJS = encoder_main.o lib/btc/encoder.o lib/btc/bitstream.o lib/btc/block.o lib/pgm/pgm.o

DECODER_OBJS = decoder_main.o lib/btc/decoder.o lib/btc/bitstream.o lib/btc/block.o lib/pgm/pgm.o

AVALIADOR_OBJS = avaliador_main.o lib/btc/evaluator.o lib/pgm/pgm.o

ALL_OBJS = $(sort $(MAIN_OBJS) $(ENCODER_OBJS) $(DECODER_OBJS) $(AVALIADOR_OBJS))

main: $(MAIN_OBJS)
	$(CC) $(MAIN_OBJS) -o $@ $(LDLIBS)

encoder: $(ENCODER_OBJS)
	$(CC) $(ENCODER_OBJS) -o $@ $(LDLIBS)

decoder: $(DECODER_OBJS)
	$(CC) $(DECODER_OBJS) -o $@ $(LDLIBS)

avaliador: $(AVALIADOR_OBJS)
	$(CC) $(AVALIADOR_OBJS) -o $@ $(LDLIBS)

%.o: %.c
	$(CC) -c $< -o $@

clean:
	rm -f main encoder decoder avaliador $(ALL_OBJS)

run: main
	./main 2 pgm_images
