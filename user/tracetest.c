#include "kernel/types.h"
#include "user/user.h"

int
main()
{
  printf("== before trace ==\n");
  uptime();

  trace(1);
  printf("== trace on ==\n");
  uptime();
  uptime();

  trace(0);
  printf("== trace off ==\n");
  uptime();

  exit(0);
}
