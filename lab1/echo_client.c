#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024
#define DEFAULT_PORT 8080
#define SERVER_HOST "localhost"

void print_usage(const char *program_name)
{
    printf("用法: %s [消息]\n", program_name);
    printf("示例:\n");
    printf("  %s \"Hello World\"\n", program_name);
    printf("  %s \"测试消息\"\n", program_name);
}

int main(int argc, char *argv[])
{
    char *message = "Hello ECHO Server";

    // 解析命令行参数
    if (argc > 1)
    {
        message = argv[1];
    }
    else if (argc == 2 && strcmp(argv[1], "-h") == 0)
    {
        print_usage(argv[0]);
        return EXIT_SUCCESS;
    }

    int client_socket;
    struct sockaddr_in server_addr;
    struct hostent *server;
    char buffer[BUFFER_SIZE];
    int bytes_sent, bytes_received;

    printf("=== ECHO客户端 ===\n");
    printf("服务器: %s:%d\n", SERVER_HOST, DEFAULT_PORT);
    printf("发送消息: %s\n\n", message);

    // 创建套接字
    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("套接字创建失败");
        return EXIT_FAILURE;
    }

    // 获取服务器信息
    if ((server = gethostbyname(SERVER_HOST)) == NULL)
    {
        fprintf(stderr, "错误: 无法解析主机地址 %s\n", SERVER_HOST);
        close(client_socket);
        return EXIT_FAILURE;
    }

    // 设置服务器地址
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(DEFAULT_PORT);

    // 填充服务器IP地址，IPv4
    if (server->h_addrtype == AF_INET)
    {
        memcpy(&server_addr.sin_addr.s_addr, server->h_addr_list[0], server->h_length);
    }
    else
    {
        fprintf(stderr, "错误: 不支持的网络地址类型\n");
        close(client_socket);
        return EXIT_FAILURE;
    }

    // 连接服务器，三次握手
    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("连接服务器失败");
        close(client_socket);
        return EXIT_FAILURE;
    }

    printf("连接成功!\n");

    // 发送消息
    bytes_sent = send(client_socket, message, strlen(message), 0);
    if (bytes_sent < 0)
    {
        perror("发送消息失败");
        close(client_socket);
        return EXIT_FAILURE;
    }

    printf("已发送 %d 字节\n", bytes_sent);

    // 设置接收超时
    struct timeval tv;
    tv.tv_sec = 5; // 5秒超时
    tv.tv_usec = 0;
    if (setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof tv) < 0)
    {
        perror("设置接收超时失败");
    }

    // 接收响应
    bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received < 0)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
        {
            fprintf(stderr, "错误: 接收超时\n");
        }
        else
        {
            perror("接收响应失败");
        }
    }
    else if (bytes_received == 0)
    {
        fprintf(stderr, "错误: 服务器关闭了连接\n");
    }
    else
    {
        buffer[bytes_received] = '\0';
        printf("服务器回复: %s\n", buffer);
        printf("成功接收 %d 字节\n", bytes_received);
    }

    // 关闭连接
    close(client_socket);
    printf("连接已关闭\n");

    printf("=== ECHO客户端测试完成 ===\n");
    return EXIT_SUCCESS;
}
