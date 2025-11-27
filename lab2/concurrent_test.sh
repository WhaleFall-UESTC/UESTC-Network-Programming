#!/bin/bash
# test_concurrent.sh
NUM_CLIENTS=10
MESSAGES=("Hello" "World" "Test" "Echo" "Server" "Concurrent" "Parallel" "Network" "Socket" "TCP")
echo "=== 并发ECHO测试 ==="
echo "启动 $NUM_CLIENTS 个并行客户端"
# 并发执行多个 simple_test.sh
for ((i=0; i<NUM_CLIENTS; i++)); do
    ./simple_test.sh "${MESSAGES[$i]}" &
done
# 等待所有后台进程完成
echo "等待所有测试完成..."
wait
echo "=== 并发测试完成 ==="