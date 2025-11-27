# Makefile for ECHO Client

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = echo_client
SOURCE = echo_client.c

# 默认目标
all: $(TARGET)

# 编译客户端
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

# 调试版本
debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

# 清理
clean:
	rm -f $(TARGET) *.o core

# 运行
run: $(TARGET)
	./$(TARGET)

# 安装（可选）
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

.PHONY: all debug clean run install
