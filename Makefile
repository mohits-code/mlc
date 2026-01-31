CC = gcc

CFLAGS = -Wall -Wextra -std=c99 -Iinclude -O3 -march=native -ffast-math

LDFLAGS = -lm

SRC = src/matrix.c src/csv.c main.c

OBJ = $(SRC:.c=.o)

EXEC = ml_app

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(EXEC)

clean:
	rm -f $(OBJ) $(EXEC)

debug: CFLAGS = -Wall -Wextra -std=c99 -Iinclude -g -O0
debug: clean all
