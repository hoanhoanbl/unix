CC = gcc
CPPFLAGS += -D_POSIX_C_SOURCE=200809L -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic
TARGET ?= fileinfo
SOURCES = src/main.c src/attributes.c src/display.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) include/fileinfo.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(TARGET) $(TARGET).exe
