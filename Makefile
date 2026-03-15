CC=gcc
CFLAGS=-Wall -Wextra -std=c99 -Iinclude
TARGET=text_processor
SOURCES=src/main.c src/console.c src/fileproc.c
HEADERS=include/console.h include/fileproc.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

test: src/test_fileproc.c $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) src/test_fileproc.c src/console.c src/fileproc.c -o test_fileproc
	./test_fileproc

clean:
	rm -f $(TARGET) test_fileproc *.txt

.PHONY: all test clean