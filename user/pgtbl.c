#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid = 0;
  int spin = 0;

  if (argc > 1)
    pid = atoi(argv[1]);
  if (argc > 2)
    spin = atoi(argv[2]);

  if (pgtbl(pid) < 0)
    fprintf(2, "pgtbl failed\n");

  if (spin) {
    for (;;) ;      // 停在用户态，供 QEMU info mem 观察同一张页表
  }
  exit(0);
}
