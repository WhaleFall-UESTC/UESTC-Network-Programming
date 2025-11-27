#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>     // For close()
#include <arpa/inet.h>  // For sockaddr_in, inet_ntop
#include <sys/socket.h> // For socket(), bind(), listen(), accept(), recv(), send()
#include <sys/time.h>   // For struct timeval (optional, but good practice for select)
#include <sys/types.h>  // For types like socklen_t
#include <errno.h>

#define PORT 8080        // 服务器监听端口
#define BUFFER_SIZE 1024 // 数据缓冲区大小
#define MAX_CLIENTS 30   // 最大客户端连接数（这里只是一个概念上的限制，fd_set实际由FD_SETSIZE限制）

int main()
{
    int listen_fd;                  // 监听套接字文件描述符
    int client_fd;                  // 接受到的客户端套接字文件描述符
    struct sockaddr_in server_addr; // 服务器地址结构
    struct sockaddr_in client_addr; // 客户端地址结构
    socklen_t client_addr_len;      // 客户端地址结构长度

    char buffer[BUFFER_SIZE]; // 数据缓冲区
    int bytes_read;           // 读取到的字节数

    fd_set master_fds; // 存储所有文件描述符的“主”集合
    fd_set read_fds;   // 每次select调用时，用于传递给select的“读”集合，select会修改它
    int max_sd;        // 最大的文件描述符值，select需要这个参数

    // 1. 创建监听套接字
    // AF_INET: IPv4协议族
    // SOCK_STREAM: 面向连接的字节流套接字 (TCP)
    // 0: 默认协议 (TCP)
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("*socket* creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Listening socket created: %d\n", listen_fd);

    // 设置套接字选项，允许地址重用，防止TIME_WAIT状态导致绑定失败
    int opt = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
    {
        perror("*setsockopt* failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }

    // 2. 配置服务器地址结构
    memset(&server_addr, 0, sizeof(server_addr)); // 清零
    server_addr.sin_family = AF_INET;             // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY;     // 绑定到所有可用网络接口
    server_addr.sin_port = htons(PORT);           // 端口号，htons将主机字节序转为网络字节序

    // 3. 绑定套接字到指定地址和端口
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("*bind* failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }
    printf("Socket bound to port %d\n", PORT);

    // 4. 启动监听，等待客户端连接
    // 10: 允许的最大等待连接队列长度
    if (listen(listen_fd, 10) == -1)
    {
        perror("*listen* failed");
        close(listen_fd);
        exit(EXIT_FAILURE);
    }
    printf("Server listening on port %d...\n", PORT);

    // 初始化文件描述符集合
    FD_ZERO(&master_fds);           // 清空主集合
    FD_SET(listen_fd, &master_fds); // 将监听套接字添加到主集合中
    max_sd = listen_fd;             // 初始时，最大的文件描述符就是监听套接字

    // 主循环，处理I/O事件
    while (1)
    {
        read_fds = master_fds; // 每次循环开始时，将主集合复制到read_fds，因为select会修改read_fds

        // 5. 调用select等待文件描述符就绪
        // 第一个参数: 最大的文件描述符值 + 1
        // 第二个参数: 读集合
        // 第三个参数: 写集合 (本例未使用)
        // 第四个参数: 异常集合 (本例未使用)
        // 第五个参数: 超时时间 (NULL表示无限等待)
        printf("\nWaiting on select... (max_sd = %d)\n", max_sd);
        int activity = select(max_sd + 1, &read_fds, NULL, NULL, NULL);

        if ((activity < 0) && (errno != EINTR))
        { // errno != EINTR 忽略被信号中断的情况
            perror("*select* error");
            break; // 发生错误，退出循环
        }

        // 6. 检查监听套接字是否就绪 (有新的连接请求)
        if (FD_ISSET(listen_fd, &read_fds))
        {
            client_addr_len = sizeof(client_addr);
            if ((client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_addr_len)) == -1)
            {
                perror("*accept* failed");
                continue; // 继续等待下一个事件
            }

            // 打印新连接信息
            char client_ip[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);
            printf("New connection accepted: socket %d from %s:%d\n", client_fd, client_ip, ntohs(client_addr.sin_port));

            // 将新接受的客户端套接字添加到主集合中
            FD_SET(client_fd, &master_fds);
            if (client_fd > max_sd)
            {
                max_sd = client_fd; // 更新最大的文件描述符
            }
        }

        // 7. 检查其他客户端套接字是否就绪 (有数据可读或连接断开)
        // 从listen_fd + 1 开始遍历，因为listen_fd已经处理过了
        for (int i = 0; i <= max_sd; i++)
        {
            // 确保不是监听套接字，并且在read_fds中被设置 (即就绪)
            if (i != listen_fd && FD_ISSET(i, &read_fds))
            {
                // 有数据可读
                bytes_read = recv(i, buffer, BUFFER_SIZE, 0);

                if (bytes_read <= 0)
                {
                    // bytes_read == 0 表示客户端正常关闭连接
                    // bytes_read < 0 表示发生错误
                    if (bytes_read == 0)
                    {
                        printf("Client disconnected: socket %d\n", i);
                    }
                    else
                    {
                        perror("*recv* error");
                    }
                    // 关闭套接字并从主集合中移除
                    close(i);
                    FD_CLR(i, &master_fds);
                    // 如果移除的是max_sd，需要重新计算max_sd (一种简单做法是重新遍历master_fds)
                    if (i == max_sd)
                    {
                        while (!FD_ISSET(max_sd, &master_fds) && max_sd >= 0)
                        {
                            max_sd--;
                        }
                    }
                }
                else
                {
                    // 成功读取数据，回显给客户端
                    buffer[bytes_read] = '\0'; // 确保字符串以null结尾
                    printf("Received from socket %d: %s", i, buffer);
                    send(i, buffer, bytes_read, 0); // 将接收到的数据发回
                    printf("Echoed to socket %d: %s", i, buffer);
                }
            }
        }
    }

    // 清理：关闭所有套接字
    for (int i = 0; i <= max_sd; i++)
    {
        if (FD_ISSET(i, &master_fds))
        {
            close(i);
        }
    }
    close(listen_fd); // 关闭监听套接字

    return 0;
}
