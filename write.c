/*===============================================
*   文件名称：open.c
*   创 建 者：     
*   创建日期：2026年04月14日
*   描    述：
================================================*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[])
{ 
    int fd, fd1;
    fd = open("1.txt",O_RDWR | O_CREAT,0664);
    
    if(fd == -1)
    {
       perror("open file\n");
       return -1;
    }
    printf("fd is %d\n",fd);

    size_t ret;
    char buf[1024]={0};
    
    lseek(fd,2,SEEK_SET);
    
    ret = read(fd,buf,sizeof(buf));
    
    if(ret == -1)
    {
      perror("read fail\n");
      return -1;
    }
    
    printf("%s",buf);
    
    lseek(fd,2,SEEK_SET);
    
    char buf1[64]="李鹏运大帅哥";
    
    size_t ret1;

    ret1 = write(fd,buf1,strlen(buf1));
    if(ret1 ==-1)
    {
      perror("write fail\n");
      return -1;
    }

    close(fd);

    return 0;
} 
