#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>  // For time() function
#include <errno.h> // For error handling

#define TIME_PORT 3737                      // TIME 服务的标准端口号
#define BUFFER_SIZE 256                     // 服务器接收数据包的缓冲区大小，TIME 协议通常不需要接收数据，但为了通用性保留
#define NTP_TO_UNIX_EPOCH_DIFF 2208988800UL // 1900年1月1日到1970年1月1日之间的秒数差

int main()
{
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[BUFFER_SIZE];
    socklen_t len;
    time_t current_unix_time;
    uint32_t time_value_ntp;

    printf("Starting TIME server on UDP port %d...\n", TIME_PORT);

    // 1. 创建 UDP socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // A. 设置服务器地址结构
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;         // IPv4
    servaddr.sin_addr.s_addr = INADDR_ANY; // 监听所有可用的网络接口
    servaddr.sin_port = htons(TIME_PORT);  // 端口号转换为网络字节序

    // B. 将 socket 绑定到指定的 IP 地址和端口号
    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("bind failed");
        close(sockfd);
        // 如果端口被占用，可能是因为上次服务器没有正确关闭，或者有其他程序在使用该端口
        fprintf(stderr, "Error: Port %d might be in use or requires root privileges.\n", TIME_PORT);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on 0.0.0.0:%d\n", TIME_PORT);

    // 2. 进入主循环，等待客户端请求
    while (1)
    {
        len = sizeof(cliaddr); // 每次调用 recvfrom 之前， len 必须初始化为结构体的大小

        // 3. 接收客户端请求 (即使是空数据包)
        // recvfrom 会阻塞，直到接收到数据或者发生错误
        ssize_t n_bytes_received = recvfrom(sockfd, (char *)buffer, BUFFER_SIZE,
                                            0, (struct sockaddr *)&cliaddr, &len);

        if (n_bytes_received < 0)
        {
            perror("recvfrom failed");
            // 对于非阻塞 socket 可能会出现 EWOULDBLOCK，但这里是阻塞 socket
            // 更可能是系统错误，此时可以考虑继续循环或退出
            fprintf(stderr, "Error receiving data. Continuing...\n");
            continue; // 继续等待下一个请求
        }

        // 打印客户端信息
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(cliaddr.sin_addr), client_ip, INET_ADDRSTRLEN);
        printf("Received %zd bytes from client %s:%d\n", n_bytes_received, client_ip, ntohs(cliaddr.sin_port));

        // 4. 获取当前时间 (UNIX epoch time)
        current_unix_time = time(NULL); // 返回从 1970/1/1 00:00:00 UTC 开始的秒数

        // 5. 将 UNIX epoch time 转换为 TIME 协议要求的 1900 epoch time
        // TIME 协议的时间戳是 32 位无符号整数
        time_value_ntp = (uint32_t)(current_unix_time + NTP_TO_UNIX_EPOCH_DIFF);

        // 6. 将时间值转换为网络字节序
        time_value_ntp = htonl(time_value_ntp);

        // 7. 将时间值发送回客户端
        ssize_t n_bytes_sent = sendto(sockfd, (const char *)&time_value_ntp, sizeof(time_value_ntp),
                                      0, (const struct sockaddr *)&cliaddr, len);

        if (n_bytes_sent < 0)
        {
            perror("sendto failed");
            fprintf(stderr, "Error sending data to client %s:%d. Continuing...\n", client_ip, ntohs(cliaddr.sin_port));
            // 发送失败但不终止服务器，继续等待其他客户端请求
        }
        else
        {
            printf("Sent %zd bytes (time value) to client %s:%d\n", n_bytes_sent, client_ip, ntohs(cliaddr.sin_port));
        }
    }

    // 理论上不会到达这里，除非循环被中断
    close(sockfd);
    return 0;
}
