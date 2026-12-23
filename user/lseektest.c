#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(void)
{
  int fd, n, p[2];
  char buf[16];

  fd = open("seek.txt", O_CREATE | O_RDWR | O_TRUNC);
  if (fd < 0) {
    printf("create seek.txt failed\n");
    exit(1);
  }
  write(fd, "0123456789", 10);
  close(fd);

  fd = open("seek.txt", O_RDONLY);
  if (fd < 0) {
    printf("open seek.txt failed\n");
    exit(1);
  }

  if (lseek(fd, 3, SEEK_SET) != 3)
    printf("SEEK_SET return wrong\n");
  n = read(fd, buf, 3);
  buf[n] = 0;
  printf("SET@3 -> %s (expect 345)\n", buf);

  if (lseek(fd, -2, SEEK_CUR) != 4)
    printf("SEEK_CUR return wrong\n");
  n = read(fd, buf, 3);
  buf[n] = 0;
  printf("CUR-2 -> %s (expect 456)\n", buf);

  if (lseek(fd, -3, SEEK_END) != 7)
    printf("SEEK_END return wrong\n");
  n = read(fd, buf, 3);
  buf[n] = 0;
  printf("END-3 -> %s (expect 789)\n", buf);

  if (lseek(fd, 0, 99) != -1)
    printf("bad whence should fail\n");
  if (lseek(fd, -100, SEEK_SET) != -1)
    printf("negative offset should fail\n");

  close(fd);

  if (pipe(p) < 0) {
    printf("pipe failed\n");
    exit(1);
  }
  if (lseek(p[0], 0, SEEK_SET) != -1)
    printf("pipe lseek should fail\n");
  close(p[0]);
  close(p[1]);

  printf("lseektest done\n");
  exit(0);
}

