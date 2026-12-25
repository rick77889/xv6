#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/syscall.h"

int
main(void)
{
  struct sysinfo info;

  if(sysinfo(&info) < 0) {
    printf("sysinfo failed\n");
    return 1;
  }

  printf("freemem: %ld bytes\n", info.freemem);
  printf("nproc: %ld\n", info.nproc);
  return 0;
}