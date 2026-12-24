#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/uproc.h"
#include "user/user.h"

int
main(void)
{
  struct uproc procs[NPROC];
  int n, i;

  memset(procs, 0, sizeof(procs));
  n = getprocs(procs, NPROC);
  if (n < 0) {
    printf("getprocs failed\n");
    exit(1);
  }

  printf("getprocs returned %d\n", n);
  for (i = 0; i < n; i++) {
    printf("pid=%d ppid=%d state=%d name=%s\n",
           procs[i].pid, procs[i].ppid, procs[i].state, procs[i].name);
  }
  exit(0);
}
