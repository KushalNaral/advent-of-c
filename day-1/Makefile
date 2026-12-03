CC = gcc

CFLAGS = -Wall -Wextra -I../../file-utils/include
LDFLAGS = -L../../file-utils/build
LDLIBS = -lfileutils

TARGET = build/main
SRC = main.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) $(LDLIBS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build
