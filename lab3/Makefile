CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS =

CLIENT_TARGET = time_client
CLIENT_SRC = time_client.c

all: $(CLIENT_TARGET)

$(CLIENT_TARGET): $(CLIENT_SRC)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

.PHONY: clean run_client

clean:
	rm -f $(CLIENT_TARGET)

run: $(CLIENT_TARGET)
	@echo "Running TIME client (default server: 132.163.97.1 - time.nist.gov)..."
	./$(CLIENT_TARGET) 132.163.97.1

run_custom: $(CLIENT_TARGET)
	@echo "Running TIME client for custom IP: $(CLIENT_IP)..."
	./$(CLIENT_TARGET) $(CLIENT_IP)

test: $(TARGET)
	./test.sh
