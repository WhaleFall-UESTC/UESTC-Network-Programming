#!/bin/bash

SERVER_TARGET="time_server"
CLIENT_TARGET="time_client"
LOCAL_SERVER_IP="127.0.0.1"
PUBLIC_TIME_SERVER_IP="132.163.97.1" # time.nist.gov

# 函数：打印消息并退出
die() {
    echo "Error: $1" >&2
    exit 1
}

# 编译所有程序
echo "--- Compiling server and client programs ---"
make all || die "Compilation failed."
echo "Compilation successful."

echo "--- Starting TIME server in background ---"
# 注意：绑 定UDP端口37可能需要 root 权限。
# 我们尝试直接运行，如果权限失败，用户需要手动使用 sudo
echo "Attempting to start server. If it fails with 'bind failed: Permission denied',"
echo "you may need to run this script with 'sudo ./test.sh'."
# 启动服务器到后台，并获取其PID
./$SERVER_TARGET & SERVER_PID=$!

if [ $? -eq 0 ]; then
    echo "Server (PID: $SERVER_PID) started. Waiting 1 second for it to initialize..."
    sleep 1
else
    echo "Server failed to start directly. Trying again with sudo if bind permission was the issue."
    sudo ./$SERVER_TARGET & SERVER_PID=$! # 尝试用 sudo 启动
    if [ $? -eq 0 ]; then
        echo "Server (PID: $SERVER_PID) started with sudo. Waiting 1 second for it to initialize..."
        sleep 1
    else
        die "Server failed to start even with sudo. Check logs for details."
    fi
fi


echo "--- Running client against local server ($LOCAL_SERVER_IP) ---"
./$CLIENT_TARGET $LOCAL_SERVER_IP

if [ $? -eq 0 ]; then
    echo "Client test against local server successful."
else
    echo "Client test against local server failed."
fi

echo "--- Testing connectivity to a public TIME server for comparison (optional) ---"
echo "Note: This runs if your local server is not occupying port 37 or runs on a different interface."
echo "Using $PUBLIC_TIME_SERVER_IP."
./$CLIENT_TARGET $PUBLIC_TIME_SERVER_IP

if [ $? -eq 0 ]; then
    echo "Client test against public server successful."
else
    echo "Client test against public server failed (this is just for comparison, might fail if firewall blocks)."
fi


echo "--- Cleaning up ---"
echo "Killing server process (PID: $SERVER_PID)..."
kill $SERVER_PID
# 等待进程退出
wait $SERVER_PID 2>/dev/null
make clean
echo "Cleanup finished."

exit 0
