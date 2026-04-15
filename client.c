/*===============================================
*   文件名称：client.c
*   创 建 者：
*   创建日期：2026年01月09日
*   描    述：gcc -o client client.c
================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUF_SIZE 1024

int main(int argc, char const *argv[]) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUF_SIZE] = {0};
    char message[BUF_SIZE] = {0};

    // 1. 创建套接字
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket 创建失败");
        return -1;
    }

    // 2. 配置服务器地址
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);

    if(inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("IP 地址无效");
        return -1;
    }

    // 3. 连接服务器
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("连接服务器失败");
        close(sock);
        return -1;
    }
    printf("成功连接服务器 %s:%d\n", SERVER_IP, SERVER_PORT);
    printf("===== 开始聊天 (输入 exit 退出) =====\n");

    // 4. 通信循环：发送 -> 接收
    while(1) {
        // 清空缓冲区
        memset(buffer, 0, BUF_SIZE);
        memset(message, 0, BUF_SIZE);

        // 从键盘输入消息
        printf("请输入：");
        fgets(message, BUF_SIZE, stdin);

        // 去掉换行符
        message[strcspn(message, "\n")] = 0;

        // 输入 exit 退出
        if (strcmp(message, "exit") == 0) {
            printf("客户端主动退出\n");
            break;
        }

        // 发送消息到服务器
        send(sock, message, strlen(message), 0);
        printf("已发送：%s\n", message);

        // 接收服务器返回的消息
        int len = recv(sock, buffer, BUF_SIZE, 0);
        if (len <= 0) {
            printf("服务器断开连接\n");
            break;
        }

        printf("服务器回复：%s\n", buffer);
    }

    // 5. 关闭套接字
    close(sock);
    printf("客户端已关闭\n");
    return 0;
}
