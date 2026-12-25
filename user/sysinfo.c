#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct sysinfo info;

  if(sysinfo(&info) < 0) {
    fprintf(2, "sysinfo failed\n");
    exit(1);
  }

  printf("freemem: %d bytes\n", (int)info.freemem);
  printf("nproc: %d\n", (int)info.nproc);

  exit(0);
}