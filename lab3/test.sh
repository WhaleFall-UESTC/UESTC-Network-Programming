#!/bin/bash

CLIENT_TARGET="time_client"
# 推荐使用 NIST 的公共 TIME 服务器 IP
# 如果这个 IP 不工作，你可能需要自行查找一个可用的公共 TIME 服务器 IP。
# 某些网络设备或ISP可能会在本地或内部提供TIME服务。
PUBLIC_TIME_SERVER_IP="132.163.97.1" # Example: time.nist.gov

# 函数：打印消息并退出
die() {
    echo "Error: $1" >&2
    exit 1
}

# 编译客户端程序
echo "--- Compiling client program ---"
make || die "Compilation failed."
echo "Compilation successful."

# 运行客户端
echo "--- Running client ---"
echo "Client connecting to public TIME server: $PUBLIC_TIME_SERVER_IP (UDP port 37)..."
./$CLIENT_TARGET $PUBLIC_TIME_SERVER_IP

# 检查客户端是否成功运行
if [ $? -eq 0 ]; then
    echo "Client test successful."
else
    echo "Client test failed. Please check network connectivity, firewall settings, and ensure $PUBLIC_TIME_SERVER_IP provides RFC 868 TIME service."
fi

echo "--- Cleaning up ---"
make clean
echo "Cleanup finished."

exit 0
