# Makefile for the single-threaded concurrent Echo server

# Compiler to use
CC = gcc

# Compiler flags:
# -Wall: Enable all standard warnings
# -g: Include debugging information
# -std=c99: Compile according to the C99 standard (adjust if needed)
CFLAGS = -Wall -g -std=c99

# Linker flags (e.g., for specific libraries, none needed for this server)
LDFLAGS = 

# Name of the server executable
SERVER_EXEC = echo_server

# Source file for the server
SERVER_SRC = echo_server.c

# Phony targets are not actual files, they are just commands
.PHONY: all clean test

# Default target: builds the server executable
all: $(SERVER_EXEC)

# Rule to build the server executable
$(SERVER_EXEC): $(SERVER_SRC)
	$(CC) $(CFLAGS) $(SERVER_SRC) -o $(SERVER_EXEC) $(LDFLAGS)
	@echo "Server executable '$(SERVER_EXEC)' built successfully."

# Rule to clean up compiled files
clean:
	@echo "Cleaning up..."
	rm -f $(SERVER_EXEC) *.o
	@echo "Clean complete."

# Rule to run the test script
test: $(SERVER_EXEC)
	@echo "Running test script..."
	./test.sh

run: $(SERVER_EXEC)
	@echo "Starting the Echo server..."
	./$(SERVER_EXEC)
