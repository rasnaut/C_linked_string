CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = main
TEST = test_linked_string

# Object files
OBJS = string_linked_list.o dialog.o

# Source files
SOURCES = string_linked_list.c dialog.c
HEADERS = string_linked_list.h dialog.h

.PHONY: all clean test run

all: $(TARGET)

$(TARGET): $(OBJS) main.c $(HEADERS)
	$(CC) $(CFLAGS) $(OBJS) main.c -o $(TARGET)

string_linked_list.o: string_linked_list.c string_linked_list.h
	$(CC) $(CFLAGS) -c string_linked_list.c -o string_linked_list.o

dialog.o: dialog.c dialog.h string_linked_list.h 
	$(CC) $(CFLAGS) -c dialog.c -o dialog.o

test_linked_string: string_linked_list.o test_main_string_linked_list.c
	$(CC) $(CFLAGS) string_linked_list.o test_main_string_linked_list.c -o $(TEST)

test: test_linked_string
	@echo "Running linked string tests..."
	./$(TEST)

run: $(TARGET)
	./$(TARGET)

valgrind: main
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./main

valgrind_test: test_linked_string
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TEST)


clean:
	rm -f *.o $(TARGET) $(TEST)

help:
	@echo "Available targets:"
	@echo "  all                    - Build main program (default)"
	@echo "  test                   - Run all tests"
	@echo "  run                    - Build and run main program"
	@echo "  clean                  - Remove compiled files"
	@echo "  help                   - Show this help message"