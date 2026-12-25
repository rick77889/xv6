#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define BUFSIZE 64

int
main(int argc, char *argv[])
{
  char buf[BUFSIZE];
  int fd;
  int n;

  // 1. 调用 write，向控制台输出
  write(1, "trace_target start\n", 19);

  // 2. 创建文件
  fd = open("trace_test.txt", O_CREATE | O_RDWR);
  if(fd < 0) {
    write(2, "open failed\n", 12);
    exit(1);
  }

  // 3. 向文件写入数据
  write(fd, "hello trace\n", 12);

  // 4. 回到文件开头，准备读取
  close(fd);
  fd = open("trace_test.txt", O_RDONLY);
  if(fd < 0) {
    write(2, "reopen failed\n", 14);
    exit(1);
  }

  // 5. 从文件读取数据
  n = read(fd, buf, BUFSIZE - 1);
  if(n > 0) {
    buf[n] = '\0';
    write(1, "read result: ", 13);
    write(1, buf, n);
  }

  close(fd);

  // 6. 调用 fork，创建子进程
  if(fork() == 0) {
    // 子进程只做一次 write
    write(1, "child process\n", 14);
    exit(0);
  }

  // 父进程等待子进程
  wait(0);

  // 7. 再输出结束信息
  write(1, "trace_target done\n", 18);

  exit(0);
}