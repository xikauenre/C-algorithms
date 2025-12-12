CC = gcc
CFLAGS = -Wall -Wextra -std=c11
SRC = src/1.c src/2.c src/3.c src/4.c src/5.c
OBJ = $(SRC:.c=.o)
TARGET = menu

all: $(TARGET)

$(TARGET): main.c $(OBJ)
	$(CC) $(CFLAGS) main.c $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run