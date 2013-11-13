CC=gcc
CFLAGS=-m32 
CLIBS2=-lc -lSDL2
CLIBS=-lc -lSDL
NASM=nasm
NFLAGS=-g -f elf32
BIN=sdl

all: clean sdl

sdl2: main.o
	$(CC) $(CFLAGS) main.o -o $(BIN) $(CLIBS2)

sdl: clean main2.o
	$(CC) $(CFLAGS) main2.o -o $(BIN) $(CLIBS)

main.o:
	$(NASM) $(NFLAGS) main.asm

main2.o:
	$(NASM) $(NFLAGS) main2.asm
clean:
	rm -rf *.o
	
#