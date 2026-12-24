#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/uproc.h"
#include "user/user.h"

static struct uproc procs[NPROC];
static int visited[NPROC];
static int n;

static void
print_indent(int depth)
{
  while (depth-- > 0)
    printf("  ");
}

static void
printtree(int idx, int depth)
{
  int i;

  if (visited[idx])
    return;
  visited[idx] = 1;

  print_indent(depth);
  printf("%s(%d)\n", procs[idx].name, procs[idx].pid);

  for (i = 0; i < n; i++) {
    if (!visited[i] && procs[i].ppid == procs[idx].pid)
      printtree(i, depth + 1);
  }
}

int
main(void)
{
  int i, root = -1;

  n = getprocs(procs, NPROC);
  if (n < 0) {
    printf("pstree: getprocs failed\n");
    exit(1);
  }

  for (i = 0; i < n; i++) {
    if (procs[i].pid == 1) {
      root = i;
      break;
    }
  }
  if (root < 0) {
    printf("pstree: init not found\n");
    exit(1);
  }

  printtree(root, 0);
  exit(0);
}
