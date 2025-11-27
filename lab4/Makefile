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

# 运行服务器 (在后台运行，或者在新终端运行)
# 注意：在 Linux/macOS 上，UDP 端口 37 通常需要 root 权限 (>1024的端口无需)，否则会报 bind failed: Permission denied
# 如果遇到权限问题，可以尝试 sudo ./time_server
run_server: $(SERVER_TARGET)
	@echo "Starting TIME server..."
	./$(SERVER_TARGET)

# 运行客户端连接本地服务器
run_client_local: $(CLIENT_TARGET)
	@echo "Running TIME client, connecting to local server (127.0.0.1)..."
	./$(CLIENT_TARGET) 127.0.0.1

# 运行客户端连接公共服务器 (供对比，需要服务器不占用端口37)
run_client_public: $(CLIENT_TARGET)
	@echo "Running TIME client, connecting to public TIME server..."
	./$(CLIENT_TARGET) 132.163.97.1

# 组合测试脚本
test: all
	@echo "--- Starting integrated server-client test ---"
	# 确保服务器程序有执行权限
	chmod +x $(SERVER_TARGET)
	# 在后台启动服务器
	@echo "Starting server in background (might require sudo for port 37 bind)..."
	@echo "You might need to run 'sudo make test' if bind fails."
	# 尝试直接运行，如果权限失败，用户需要手动sudo
	./$(SERVER_TARGET) & SERVER_PID=$!
	@echo "Server process ID: $$SERVER_PID"
	sleep 1 # 等待服务器启动

	# 运行客户端连接本地服务器
	@echo "----------------------------------------"
	@echo "Running client against local server:"
	./$(CLIENT_TARGET) 127.0.0.1
	@echo "----------------------------------------"

	# 杀掉后台服务器进程
	@echo "Killing server process (PID: $$SERVER_PID)..."
	kill $$SERVER_PID
	@echo "Integrated test finished."

