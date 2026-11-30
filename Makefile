CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude

SRC_DIR = src
BIN_DIR = bin
TARGET = $(BIN_DIR)/bus_system
TEST_TARGET = $(BIN_DIR)/test_bus
SOURCES = $(wildcard $(SRC_DIR)/*.c)
TEST_SOURCES = tests/test_bus.c $(SRC_DIR)/bus.c $(SRC_DIR)/reservation.c
HEADERS = $(wildcard include/*.h)

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

$(TEST_TARGET): $(TEST_SOURCES) $(HEADERS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(BIN_DIR)
