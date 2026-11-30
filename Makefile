CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -pedantic
LDFLAGS ?=

SRC = src/main.c src/student.c
OBJ = $(SRC:.c=.o)
BIN = student_manager

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(BIN)

run: $(BIN)
	./$(BIN)

.PHONY: all clean run
