CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS =

# 目标程序名称
CLIENT_TARGET = time_client

# 源文件
CLIENT_SRC = time_client.c

all: $(CLIENT_TARGET)

# 编译客户端
$(CLIENT_TARGET): $(CLIENT_SRC)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

.PHONY: clean run_client

clean:
	rm -f $(CLIENT_TARGET)

run: $(CLIENT_TARGET)
	@echo "Running TIME client (default server: 132.163.97.1 - time.nist.gov)..."
	./$(CLIENT_TARGET) 132.163.97.1

# 允许通过环境变量指定客户端IP
run_custom: $(CLIENT_TARGET)
	@echo "Running TIME client for custom IP: $(CLIENT_IP)..."
	./$(CLIENT_TARGET) $(CLIENT_IP)

test: $(TARGET)
	./test.sh
