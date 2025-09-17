# Ford-Fulkerson Algorithm Makefile
# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -g
DEBUG_FLAGS = -DDEBUG -g -O0
SRCDIR = src
TESTDIR = tests
OBJDIR = obj
BINDIR = bin
EXAMPLEDIR = examples

# Target executable
TARGET = $(BINDIR)/ford_fulkerson
TEST_TARGET = $(BINDIR)/test_ford_fulkerson

# Source files
SOURCES = $(SRCDIR)/utils.c $(SRCDIR)/graph.c $(SRCDIR)/path.c $(SRCDIR)/flow_network.c $(SRCDIR)/main.c
TEST_SOURCES = $(SRCDIR)/utils.c $(SRCDIR)/graph.c $(SRCDIR)/path.c $(SRCDIR)/flow_network.c $(TESTDIR)/test_main.c

# Object files
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
TEST_OBJECTS = $(OBJDIR)/utils.o $(OBJDIR)/graph.o $(OBJDIR)/path.o $(OBJDIR)/flow_network.o $(OBJDIR)/test_main.o

# Header dependencies
HEADERS = $(SRCDIR)/utils.h $(SRCDIR)/graph.h $(SRCDIR)/path.h $(SRCDIR)/flow_network.h

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJDIR) $(BINDIR)

# Build main executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@
	@echo "Build complete: $@"

# Build test executable
test: directories $(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJECTS)
	$(CC) $(TEST_OBJECTS) -o $@
	@echo "Test build complete: $@"

# Compile source files to object files
$(OBJDIR)/%.o: $(SRCDIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile test files to object files
$(OBJDIR)/%.o: $(TESTDIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Debug build
debug: CFLAGS += $(DEBUG_FLAGS)
debug: clean directories $(TARGET)
	@echo "Debug build complete"

# Run the program
run: $(TARGET)
	./$(TARGET)

# Run with demo
demo: $(TARGET)
	./$(TARGET) --demo

# Run interactive mode
interactive: $(TARGET)
	./$(TARGET) --interactive

# Run benchmarks
benchmark: $(TARGET)
	./$(TARGET) --benchmark

# Run tests
run-tests: $(TEST_TARGET)
	./$(TEST_TARGET)

# Memory check with valgrind (if available)
valgrind: $(TARGET)
	@which valgrind > /dev/null || (echo "Valgrind not found. Install valgrind for memory checking."; exit 1)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET) --demo

# Clean build files
clean:
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "Clean complete"

# Create example input files
examples: directories
	@mkdir -p $(EXAMPLEDIR)
	@echo "Creating example input files..."
	@echo "4 5 0 3" > $(EXAMPLEDIR)/simple.txt
	@echo "0 1 20" >> $(EXAMPLEDIR)/simple.txt
	@echo "0 2 10" >> $(EXAMPLEDIR)/simple.txt
	@echo "1 3 10" >> $(EXAMPLEDIR)/simple.txt
	@echo "2 3 20" >> $(EXAMPLEDIR)/simple.txt
	@echo "1 2 5" >> $(EXAMPLEDIR)/simple.txt
	@echo ""
	@echo "6 10 0 5" > $(EXAMPLEDIR)/complex.txt
	@echo "0 1 16" >> $(EXAMPLEDIR)/complex.txt
	@echo "0 2 13" >> $(EXAMPLEDIR)/complex.txt
	@echo "1 2 10" >> $(EXAMPLEDIR)/complex.txt
	@echo "1 3 12" >> $(EXAMPLEDIR)/complex.txt
	@echo "2 1 4" >> $(EXAMPLEDIR)/complex.txt
	@echo "2 4 14" >> $(EXAMPLEDIR)/complex.txt
	@echo "3 2 9" >> $(EXAMPLEDIR)/complex.txt
	@echo "3 5 20" >> $(EXAMPLEDIR)/complex.txt
	@echo "4 3 7" >> $(EXAMPLEDIR)/complex.txt
	@echo "4 5 4" >> $(EXAMPLEDIR)/complex.txt
	@echo "Example files created in $(EXAMPLEDIR)/"

# Test with example files
test-examples: $(TARGET) examples
	@echo "Testing with simple example..."
	./$(TARGET) --file $(EXAMPLEDIR)/simple.txt
	@echo ""
	@echo "Testing with complex example..."
	./$(TARGET) --file $(EXAMPLEDIR)/complex.txt

# Install (copy to /usr/local/bin if desired)
install: $(TARGET)
	@echo "Installing to /usr/local/bin (requires sudo)..."
	sudo cp $(TARGET) /usr/local/bin/ford_fulkerson
	@echo "Installation complete"

# Uninstall
uninstall:
	@echo "Removing from /usr/local/bin..."
	sudo rm -f /usr/local/bin/ford_fulkerson
	@echo "Uninstall complete"

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build the main executable (default)"
	@echo "  test         - Build test executable"
	@echo "  debug        - Build with debug flags"
	@echo "  run          - Build and run the program"
	@echo "  demo         - Run demonstration mode"
	@echo "  interactive  - Run interactive mode"
	@echo "  benchmark    - Run performance benchmarks"
	@echo "  run-tests    - Build and run tests"
	@echo "  valgrind     - Run with memory checking (requires valgrind)"
	@echo "  examples     - Create example input files"
	@echo "  test-examples- Test with example files"
	@echo "  clean        - Remove build files"
	@echo "  install      - Install to system (requires sudo)"
	@echo "  uninstall    - Remove from system (requires sudo)"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make                    # Build the program"
	@echo "  make run                # Build and run"
	@echo "  make demo               # Run demonstration"
	@echo "  make test-examples      # Test with sample files"
	@echo "  make valgrind           # Check for memory leaks"

# Phony targets
.PHONY: all test debug run demo interactive benchmark run-tests valgrind clean examples test-examples install uninstall help directories