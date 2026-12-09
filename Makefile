CC := gcc
CFLAGS := -Wall -Wextra -Wpedantic -std=c11 -g -O2
CPPFLAGS := -Iinclude

TARGET := crc32
TEST_TARGET := test_crc32

SRC := src/main.c src/crc32.c src/file_crc32.c
TEST_SRC := tests/test_crc32.c src/crc32.c
HEADERS := $(wildcard include/*.h)

SAMPLE_FILE := tests/sample.bin
EMPTY_FILE := tests/empty.bin
LARGE_FILE := tests/large.bin

.PHONY: all test test-unit test-file test-large clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) -o $@

$(TEST_TARGET): $(TEST_SRC) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TEST_SRC) -o $@

test: test-unit test-file

test-unit: $(TEST_TARGET)
	./$(TEST_TARGET)

test-file: $(TARGET)
	printf '123456789' > $(SAMPLE_FILE)
	truncate -s 0 $(EMPTY_FILE)
	test "$$(./$(TARGET) $(SAMPLE_FILE))" = "CBF43926"
	test "$$(./$(TARGET) $(EMPTY_FILE))" = "00000000"
	! ./$(TARGET) tests/nonexistent.bin
	! ./$(TARGET) tests
	! ./$(TARGET)
	@echo "All file tests passed!"

test-large: $(TARGET)
	truncate -s 0 $(LARGE_FILE)
	truncate -s 5G $(LARGE_FILE)
	test "$$(/usr/bin/time -v ./$(TARGET) $(LARGE_FILE))" = "193838C3"
	@echo "Large file test passed!"

clean:
	rm -f $(TARGET) $(TEST_TARGET)
	rm -f $(SAMPLE_FILE) $(EMPTY_FILE) $(LARGE_FILE)
