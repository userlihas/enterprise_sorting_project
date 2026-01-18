CC=gcc
CFLAGS=-std=c11 -O2 -Wall -Wextra
LDFLAGS=

SRC=benchmark.c utils.c sequential_bubble.c
OBJ=$(SRC:.c=.o)
TARGET=app.exe

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
