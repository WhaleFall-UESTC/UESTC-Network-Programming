#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <signal.h>
#include <sys/wait.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define BUFFER_SIZE 4096

typedef struct {
    int client_socket;
    struct sockaddr_in client_addr;
    int client_id;
} ClientInfo;

void handle_client(void *arg) {
    ClientInfo *client = (ClientInfo *)arg;
    int client_socket = client->client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    
    printf("客户端 %d 已连接，IP: %s, 端口: %d\n", 
           client->client_id, 
           inet_ntoa(client->client_addr.sin_addr), 
           ntohs(client->client_addr.sin_port));
    
    while ((bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("客户端 %d 发送: %s", client->client_id, buffer);
        
        // 回显数据
        if (send(client_socket, buffer, bytes_received, 0) < 0) {
            perror("发送失败");
            break;
        }
    }
    
    printf("客户端 %d 已断开连接\n", client->client_id);
    close(client_socket);
    free(client);
    pthread_exit(NULL);
}

void cleanup_children(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    pthread_t thread_id;
    int client_count = 0;
    
    // 注册SIGCHLD信号处理函数
    signal(SIGCHLD, cleanup_children);
    
    // 创建套接字
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("套接字创建失败");
        exit(EXIT_FAILURE);
    }
    
    // 设置套接字选项
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt失败");
        exit(EXIT_FAILURE);
    }
    
    // 配置服务器地址
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // 绑定套接字
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("绑定失败");
        exit(EXIT_FAILURE);
    }
    
    // 监听连接
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("监听失败");
        exit(EXIT_FAILURE);
    }
    
    printf("ECHO服务器启动，监听端口: %d\n", PORT);
    printf("等待客户端连接...\n");
    
    // 主循环接受连接
    while (1) {
        // 接受新的客户端连接
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("接受连接失败");
            continue;
        }
        
        // 为客户端创建信息结构
        ClientInfo *client = (ClientInfo *)malloc(sizeof(ClientInfo));
        if (!client) {
            perror("内存分配失败");
            close(client_socket);
            continue;
        }
        
        client->client_socket = client_socket;
        client->client_addr = client_addr;
        client->client_id = ++client_count;
        
        // 创建线程处理客户端
        if (pthread_create(&thread_id, NULL, (void *)handle_client, (void *)client) != 0) {
            perror("线程创建失败");
            free(client);
            close(client_socket);
            continue;
        }
        
        // 分离线程，使其结束后自动释放资源
        pthread_detach(thread_id);
    }
    
    close(server_socket);
    return 0;
}
