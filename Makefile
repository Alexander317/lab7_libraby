CC = cc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2
TARGET = library

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c

debug: main.c
	$(CC) -Wall -Wextra -Wpedantic -std=c11 -g -fsanitize=address,undefined -o $(TARGET) main.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all debug run clean
