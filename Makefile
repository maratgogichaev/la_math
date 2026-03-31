### 2. Файл: `Makefile`
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -Iinclude
LDFLAGS = -lm

SRC_DIR = src
TEST_DIR = tests

SOURCES = $(SRC_DIR)/vector.c $(SRC_DIR)/matrix.c
TEST_SOURCES = $(TEST_DIR)/main.c $(TEST_DIR)/test_vector.c $(TEST_DIR)/test_matrix.c

TARGET = run_tests

all: $(TARGET)

$(TARGET): $(SOURCES) $(TEST_SOURCES)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)