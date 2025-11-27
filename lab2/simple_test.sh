#!/bin/bash
# simple_test.sh - 发送消息给ECHO服务器并返回回复
# 检查参数
if [ $# -ne 1 ]; then
    echo "用法: $0 \"消息内容\""
    echo "示例: $0 \"Hello World\""
    exit 1
fi
# 配置
SERVER_HOST="localhost"
SERVER_PORT=8080
MESSAGE="$1"
echo "发送消息: $MESSAGE"
# 使用 nc 发送消息并接收响应
RESPONSE=$(echo "$MESSAGE" | nc $SERVER_HOST $SERVER_PORT 2>/dev/null)
# 检查响应
if [ -n "$RESPONSE" ]; then
    echo "服务器回复: $RESPONSE"
    exit 0
else
    echo "错误: 未收到服务器回复"
    exit 1
fi