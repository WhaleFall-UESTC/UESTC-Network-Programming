# 简单的ECHO服务器项目Makefile

CC = gcc
CFLAGS = -Wall -pthread

TARGET = echo_server

all: $(TARGET)

$(TARGET): echo_server.c
	$(CC) $(CFLAGS) -o $(TARGET) echo_server.c

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	@echo "=== 运行简单测试 ==="
	chmod +x simple_test.sh
	./simple_test.sh $(ECHO)

test_interactive: $(TARGET)
	@echo "=== 运行交互式测试 ==="
	chmod +x interactive_test.sh
	./interactive_test.sh

test_concurrent: $(TARGET)
	@echo "=== 运行并发测试 ==="
	chmod +x concurrent_test.sh
	./concurrent_test.sh

help:
	@echo "可用命令:"
	@echo "  make          - 编译程序"
	@echo "  make clean    - 清理编译文件"
	@echo "  make run      - 运行服务器"
	@echo "  make test     - 运行简单测试"
	@echo "  make test_interactive - 运行交互式测试"
	@echo "  make test_concurrent - 运行并发测试"
