CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
LDLIBS = -lpthread

SRC_DIR = src
BIN_DIR = bin
TARGET = $(BIN_DIR)/bus_system
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/auth.c $(SRC_DIR)/bus.c $(SRC_DIR)/reservation.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCES)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(SOURCES) $(LDLIBS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BIN_DIR)
