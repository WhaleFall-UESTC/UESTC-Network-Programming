#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>     // 用于时间转换
#include <errno.h>    // For error codes like EWOULDBLOCK
#include <sys/time.h> // For struct timeval

#define TIME_PORT 37      // TIME 服务的标准端口号
#define BUFFER_SIZE 4     // TIME 服务返回一个 32 位无符号整数
#define TIMEOUT_SECONDS 5 // 接收超时时间

// 1900年1月1日到1970年1月1日之间的秒数差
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
        fprintf(stderr, "Usage: %s <server_ip_address>\n", argv[0]);
        fprintf(stderr, "Example: %s 127.0.0.1 (for local server)\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server_arg = argv[1];
    int sockfd;
    struct sockaddr_in servaddr;
    uint32_t buffer;
    ssize_t n_bytes;

    printf("Attempting to connect to TIME server at %s:%d\n", server_arg, TIME_PORT);

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(TIME_PORT);

    if (inet_pton(AF_INET, server_arg, &servaddr.sin_addr) <= 0)
    {
        fprintf(stderr, "Invalid server IP address: %s. Please provide a numeric IP address.\n", server_arg);
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    struct timeval tv;
    tv.tv_sec = TIMEOUT_SECONDS;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0)
    {
        perror("setsockopt failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Sending empty UDP packet...\n");
    if (sendto(sockfd, NULL, 0, 0, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    socklen_t len = sizeof(servaddr);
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

    char received_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(servaddr.sin_addr), received_ip, INET_ADDRSTRLEN);
    printf("Received %zd bytes from %s:%d\n", n_bytes, received_ip, ntohs(servaddr.sin_port));

    print_current_time(buffer);

    close(sockfd);

    return 0;
}
