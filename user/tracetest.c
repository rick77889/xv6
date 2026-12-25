#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/syscall.h"

int
main(void)
{
  trace(1 << SYS_write);

  int pid = fork();
  if(pid == 0) {
    printf("child\n");
    exit(0);
  }

  wait(0);
  printf("parent\n");
  return 0;
}