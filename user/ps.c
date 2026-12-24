#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/uproc.h"
#include "user/user.h"

static char *
statename(int state)
{
  switch (state) {
  case UPROC_UNUSED:   return "unused";
  case UPROC_USED:     return "used";
  case UPROC_SLEEPING: return "sleeping";
  case UPROC_RUNNABLE: return "runnable";
  case UPROC_RUNNING:  return "running";
  case UPROC_ZOMBIE:   return "zombie";
  default:             return "unknown";
  }
}

static void
print_spaces(int n)
{
  while (n-- > 0)
    printf(" ");
}

static int
numwidth(int x)
{
  int w = 1;

  if (x < 0) {
    w++;
    x = -x;
  }
  while (x >= 10) {
    x /= 10;
    w++;
  }
  return w;
}

// 左对齐打印整数：后面补空格，总宽度为 width
static void
print_ljust_int(int x, int width)
{
  int w = numwidth(x);

  printf("%d", x);
  if (w < width)
    print_spaces(width - w);
}

// 左对齐打印字符串：后面补空格，总宽度为 width
static void
print_ljust(const char *s, int width)
{
  int len = strlen(s);

  printf("%s", s);
  if (len < width)
    print_spaces(width - len);
}

int
main(void)
{
  struct uproc procs[NPROC];
  int n, i;

  n = getprocs(procs, NPROC);
  if (n < 0) {
    printf("ps: getprocs failed\n");
    exit(1);
  }

  // PID 列宽 5，PPID 列宽 5，STATE 列宽 8，列间空两格
  print_ljust("PID", 5);
  printf("  ");
  print_ljust("PPID", 5);
  printf("  ");
  print_ljust("STATE", 8);
  printf("  NAME\n");

  for (i = 0; i < n; i++) {
    print_ljust_int(procs[i].pid, 5);
    printf("  ");
    print_ljust_int(procs[i].ppid, 5);
    printf("  ");
    print_ljust(statename(procs[i].state), 8);
    printf("  %s\n", procs[i].name);
  }

  exit(0);
}
