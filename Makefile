# Works with NetBSD make (BSD make). Avoid GNU-only syntax such as ifdef.
CC ?= cc
CPPFLAGS += -D_XOPEN_SOURCE=700 -D_NETBSD_SOURCE -Iinclude
CFLAGS += -std=c11
WARNFLAGS = -Wall -Wextra -Wpedantic
# Strict check before pushing your part: make clean && make EXTRA_CFLAGS=-Werror
EXTRA_CFLAGS =
TARGET ?= fileinfo
SOURCES = src/main.c src/attributes.c src/display.c

.PHONY: all check clean

all: $(TARGET)

$(TARGET): $(SOURCES) include/fileinfo.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARNFLAGS) $(EXTRA_CFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

check: $(TARGET)
	sh tests/run_tests.sh ./$(TARGET)

clean:
	rm -f $(TARGET)
