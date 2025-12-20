CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS =

# 目标程序名称
SERVER_TARGET = time_server
CLIENT_TARGET = time_client

# 源文件
SERVER_SRC = time_server.c
CLIENT_SRC = time_client.c

all: $(SERVER_TARGET) $(CLIENT_TARGET)

# 编译服务器
$(SERVER_TARGET): $(SERVER_SRC)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

# 编译客户端
$(CLIENT_TARGET): $(CLIENT_SRC)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

.PHONY: clean run_server run_client test

clean:
	rm -f $(SERVER_TARGET) $(CLIENT_TARGET)

run_server: $(SERVER_TARGET)
	@echo "Starting TIME server..."
	./$(SERVER_TARGET)

# 运行客户端连接本地服务器
run_client_local: $(CLIENT_TARGET)
	@echo "Running TIME client, connecting to local server (127.0.0.1)..."
	./$(CLIENT_TARGET) 127.0.0.1
