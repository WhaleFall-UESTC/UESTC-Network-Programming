# Makefile for ECHO Client

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = echo_client
SOURCE = echo_client.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

clean:
	rm -f $(TARGET) *.o echo_client

run: $(TARGET)
	./$(TARGET)

server:
	python3 simple_echo_server.py

detect:
	lsof -i :8080

kill:
	kill -9 $(PID)

.PHONY: all debug clean run install
