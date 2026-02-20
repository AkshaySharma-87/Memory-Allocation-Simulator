CC = gcc
CFLAGS = -Iinclude -Wall

SRC = main.c src/memory.c src/randomallocator.c
OUT = memory_simulator

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run:
	./$(OUT)

clean:
	del /Q $(OUT).exe 2>nul || rm -f $(OUT)
