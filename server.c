/*===============================================
*   文件名称：server.c
*   创 建 者：     
*   创建日期：2026年04月15日
*   描    述：
================================================*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>   // struct sockaddr_in、htons等头文件
#include <arpa/inet.h>    // inet_ntoa 头文件
#include <unistd.h>       // close、read、write 头文件 
#include <string.h>  

int main(int argc, char *argv[])
{ 
    int server_fd;
    int new_socket;//通信套接字

    struct sockaddr_in address;

    int addrlen = sizeof(address);
    
    server_fd = socket(AF_INET,SOCK_STREAM,0);
    if(server_fd<0)
    {
        perror("server fail\n");
        return -1;
    }

    printf("套接字创建成功！\n");
    
    address.sin_family = AF_INET; //IPv4
    address.sin_addr.s_addr = INADDR_ANY;//绑定所有可用的端口
    address.sin_port = htons(8080);//端口

    //bind绑定套接字
    int ret;
    ret = bind(server_fd,(struct sockaddr *)&address,addrlen);
    if(ret <0)
    {
        perror("bind error\n");
        return -1;
    }

    printf("绑定端口：8080成功！\n");

    //监听
    //3：处理3次握手的队列为3个
    
    ret = listen(server_fd,3);
    if(ret <0)
    {
      perror("listen fail\n");
      return -1;
    }

    printf("开始监听.......");

    while(1)
    {
       printf("正在等待客户端连接.....\n");
       //监听套接字、地址结构体、长度
       new_socket = accept(server_fd,(struct sockaddr *)&address,(socklen_t*)&addrlen);
       if(new_socket<0)
       {
           perror("通信套接字 error\n");
           return -1;
       }

       printf("连接成功！IP：%s,port: %d\n",inet_ntoa(address.sin_addr),ntohs(address.sin_port));
       
       char buf[1024] = {0}; 

       while(1)
       {
          //和客户端的通信
          //用数组搞一个缓冲区，用上read、write写文件IO相关
          memset(buf, 0, sizeof(buf));

          // 读取客户端发来的消息
          int len = read(new_socket, buf, sizeof(buf));
          if(len <= 0)
          {
              printf("客户端断开连接\n");
              break;
          }

          printf("收到客户端：%s\n", buf);

          // 回复消息给客户端
          char reply[1024] = "服务端已收到：";
          strcat(reply, buf);
          write(new_socket, reply, strlen(reply));
          
          }

          close(new_socket);
    }
    close(server_fd);
    return 0;
} 
