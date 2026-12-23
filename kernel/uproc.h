#ifndef UPROC_H
#define UPROC_H

#define UPROC_NAME 16

struct uproc {
  int pid;
  int ppid;
  int state;
  char name[UPROC_NAME];
};

enum uproc_state {
  UPROC_UNUSED   = 0,
  UPROC_USED     = 1,
  UPROC_SLEEPING = 2,
  UPROC_RUNNABLE = 3,
  UPROC_RUNNING  = 4,
  UPROC_ZOMBIE   = 5
};

#endif
