CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c17 -Iinclude

TARGET = linux-system-explorer
SOURCES = src/main.c src/system_info.c

TEST_TARGET = test-system-info
TEST_SOURCES = tests/test_system_info.c src/system_info.c

all: $(TARGET)

$(TARGET): $(SOURCES) include/system_info.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

$(TEST_TARGET): $(TEST_SOURCES) include/system_info.h
	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: all test clean
