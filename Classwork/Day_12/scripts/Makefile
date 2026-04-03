CC = gcc
CFLAGS = -c
OFLAGS = -o

SRC = ./src
OBJ = ./bin
BIN = ./bin
INC = ./inc

#Target: dependencies
#	cmd to create Tar
ALL: $(BIN)/function $(BIN)/function2 $(BIN)/pointer1

$(BIN)/function: $(SRC)/function.c
	$(CC) $(OFLAGS) $(BIN)/function $(src)/function.c

$(BIN)/function2: $(SRC)/function2.c
	$(CC) $(OFLAGS) $(BIN)/function2 $(src)/function2.c

$(BIN)/pointer1: $(SRC)/pointer1.c
	$(CC) $(OFLAGS) $(BIN)/pointer1 $(src)/pointer1.c