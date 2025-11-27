#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>  // 用于时间转换
#include <errno.h> // For error codes like EWOULDBLOCK
#include <sys/time.h>

#define TIME_PORT 37      // TIME 服务的标准端口号
#define BUFFER_SIZE 4     // TIME 服务返回一个 32 位无符号整数
#define TIMEOUT_SECONDS 5 // 接收超时时间

// 1900年1月1日到1970年1月1日之间的秒数差
// (70年 * 365天/年 + 17个闰年) * 24小时/天 * 60分钟/小时 * 60秒/分钟
// 17个闰年：1904, 08, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68
#define NTP_TO_UNIX_EPOCH_DIFF 2208988800UL

void print_current_time(uint32_t ntp_time)
{
    // 将网络字节序转换为本机字节序
    uint32_t seconds_since_1900 = ntohl(ntp_time);

    // 将时间戳从1900年基准转换为1970年UNIX基准
    time_t unix_time = (time_t)(seconds_since_1900 - NTP_TO_UNIX_EPOCH_DIFF);

    // 将 time_t 转换为可读的本地时间
    char *time_string = ctime(&unix_time);
    if (time_string != NULL)
    {
        // ctime 返回的字符串末尾包含换行符，我们手动移除
        time_string[strlen(time_string) - 1] = '\0';
        printf("Current UTC Time: %s\n", time_string);
    }
    else
    {
        perror("Error converting time");
    }
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <server_ip_address_or_hostname>\n", argv[0]);
        // 建议使用公共 TIME 服务器，例如 time.nist.gov 的 IP 地址
        fprintf(stderr, "Example: %s 132.163.97.1\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server_arg = argv[1]; // 可以是IP地址或域名
    int sockfd;
    struct sockaddr_in servaddr;
    uint32_t buffer; // 用来接收32位时间值
    ssize_t n_bytes;

    printf("Attempting to connect to TIME server at %s:%d\n", server_arg, TIME_PORT);

    // 1. 创建 UDP socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // 设置服务器地址结构
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(TIME_PORT); // 端口号转换为网络字节序

    // 将 IP 地址字符串或域名转换为网络地址
    // 注意：inet_pton 不支持域名，需要使用 getaddrinfo
    // 对于这个实验，我们假设输入的是IP地址，如果需要域名解析，需要引入 <netdb.h> 并使用 getaddrinfo
    if (inet_pton(AF_INET, server_arg, &servaddr.sin_addr) <= 0)
    {
        // 如果不是有效的IP地址，尝试作为域名解析（额外功能，超出本次实验的最低要求）
        // 为了简单起见，我们暂时只处理IP地址
        fprintf(stderr, "Invalid server IP address: %s. Please provide a numeric IP address.\n", server_arg);
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // 2. 设置接收超时
    struct timeval tv;
    tv.tv_sec = TIMEOUT_SECONDS;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0)
    {
        perror("setsockopt failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // 3. 发送一个空的数据包到服务器
    printf("Sending empty UDP packet...\n");
    if (sendto(sockfd, NULL, 0, 0, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // 4. 接收服务器的响应
    socklen_t len = sizeof(servaddr); // 用于 recvfrom 返回源地址信息
    printf("Waiting for response from server (timeout: %d seconds)...\n", TIMEOUT_SECONDS);
    n_bytes = recvfrom(sockfd, &buffer, BUFFER_SIZE, 0, (struct sockaddr *)&servaddr, &len);

    if (n_bytes < 0)
    {
        if (errno == EWOULDBLOCK || errno == EAGAIN)
        {
            fprintf(stderr, "Timeout: No response received from server within %d seconds.\n", TIMEOUT_SECONDS);
            fprintf(stderr, "Possible reasons: Server unresponsive, firewall blocking UDP port %d, or incorrect server IP.\n", TIME_PORT);
        }
        else
        {
            perror("recvfrom failed");
        }
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    else if (n_bytes != BUFFER_SIZE)
    {
        fprintf(stderr, "Received incorrect number of bytes: %zd (expected %d)\n", n_bytes, BUFFER_SIZE);
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // A. 重新打印确认信息，因为 recvfrom 可能会填充 servaddr
    char received_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(servaddr.sin_addr), received_ip, INET_ADDRSTRLEN);
    printf("Received %zd bytes from %s:%d\n", n_bytes, received_ip, ntohs(servaddr.sin_port));

    // 5. 解析并显示时间
    print_current_time(buffer); // buffer已经是网络字节序的32位时间值

    // 6. 关闭 socket
    close(sockfd);

    return 0;
}
