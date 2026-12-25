#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int mask;

  if(argc < 2) {
    fprintf(2, "usage: trace mask program [args...]\n");
    exit(1);
  }

  mask = atoi(argv[1]);

  if(trace(mask) < 0) {
    fprintf(2, "trace: failed\n");
    exit(1);
  }

  if(fork() == 0) {
    // 子进程：把 argv[2...] 作为新程序的参数
    exec(argv[2], &argv[2]);

    // exec 成功后不会执行到这里
    fprintf(2, "trace: exec %s failed\n", argv[2]);
    exit(1);
  }

  // 父进程等待子进程结束
  wait(0);
  exit(0);
}