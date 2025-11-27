#!/bin/bash
# test_echo_interactive.sh
SERVER_HOST="localhost"
SERVER_PORT=8080
echo "=== ECHO服务器交互式测试 ==="
echo "连接到 $SERVER_HOST:$SERVER_PORT"
echo "输入 'quit' 退出测试"
echo "--------------------------------"
# 使用telnet保持持久连接
telnet $SERVER_HOST $SERVER_PORT
echo "测试结束"