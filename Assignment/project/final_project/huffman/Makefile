CC=gcc
INCDIRS=-I
OPT=-O0
CFLAGS = -Wall -Wextra -g $(INCDIR) $(OPT) 

CFILES = main.c huffman.c  
OBJECTS = main.o huffman.o 

BINARY=bin

all: $(BINARY)

$(BINARY): $(OBJECTS)
	@echo "Compiling Output files" 
	$(CC) -o $@ $^ -lm

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $^ -lm


clean:
	rm *.o $(BINARY)