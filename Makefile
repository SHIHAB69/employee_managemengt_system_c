# Makefile for Employee Management System

# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -std=c99

# Target executable name
TARGET = employee_system

# Source file
SOURCE = main.c

# Default target
all: $(TARGET)

# Compile the program
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

# Clean build files
clean:
	rm -f $(TARGET)
	rm -f $(TARGET).exe
	rm -f employees.dat

# Run the program
run: $(TARGET)
	./$(TARGET)

# Install (copy to /usr/local/bin on Unix-like systems)
install: $(TARGET)
	sudo cp $(TARGET) /usr/local/bin/

# Uninstall
uninstall:
	sudo rm -f /usr/local/bin/$(TARGET)

# Help
help:
	@echo "Available targets:"
	@echo "  all       - Compile the program (default)"
	@echo "  clean     - Remove compiled files and data"
	@echo "  run       - Compile and run the program"
	@echo "  install   - Install to system (requires sudo)"
	@echo "  uninstall - Remove from system (requires sudo)"
	@echo "  help      - Show this help message"

.PHONY: all clean run install uninstall help 