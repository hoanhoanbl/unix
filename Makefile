CC ?= cc
CPPFLAGS += -D_XOPEN_SOURCE=700 -Iinclude
CFLAGS += -std=c11 -Wall -Wextra -Wpedantic
TARGET ?= fileinfo
SOURCES = src/main.c src/attributes.c src/display.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) include/fileinfo.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f $(TARGET)
