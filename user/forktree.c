#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void __attribute__((noreturn))
run(char *path)
{
  char *argv[2];

  argv[0] = path;
  argv[1] = 0;
  exec(path, argv);
  printf("forktree: exec %s failed\n", path);
  exit(1);
}

static void __attribute__((noreturn))
stayalive(void)
{
  pause(1000);
  exit(0);
}

int
main(void)
{
  int c1, c2, g;

  // 第一个孩子：先 fork 出孙子 leaf_a，自己再变成 child_one
  c1 = fork();
  if (c1 < 0) {
    printf("forktree: fork failed\n");
    exit(1);
  }
  if (c1 == 0) {
    g = fork();
    if (g < 0)
      exit(1);
    if (g == 0)
      run("leaf_a");
    run("child_one");
  }

  // 第二个孩子：fork 出两个孙子 leaf_b、leaf_c，自己变成 child_two
  c2 = fork();
  if (c2 < 0) {
    printf("forktree: fork failed\n");
    exit(1);
  }
  if (c2 == 0) {
    g = fork();
    if (g < 0)
      exit(1);
    if (g == 0)
      run("leaf_b");

    g = fork();
    if (g < 0)
      exit(1);
    if (g == 0)
      run("leaf_c");

    run("child_two");
  }

  // 父进程停在这里保持 forktree 这个名字
  pause(20);
  printf("forktree: tree ready (parent pid %d)\n", getpid());
  stayalive();
  return 0;
}
