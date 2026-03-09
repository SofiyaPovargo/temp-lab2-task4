CC=gcc
CFLAGS=-Wall -Wextra -std=c99 -O2 -Iinclude
TARGET=bin/text_processor
SRCDIR=src
INCDIR=include
OBJDIR=obj
SOURCES=$(wildcard $(SRCDIR)/*.c)
OBJECTS=$(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJECTS) | bin/
	$(CC) $(OBJECTS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c | obj/
	$(CC) $(CFLAGS) -c $< -o $@

bin/:
	mkdir -p bin/

obj/:
	mkdir -p obj/

clean:
	rm -rf bin/ obj/

rebuild: clean all

test: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild test
