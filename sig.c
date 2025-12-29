#include "syslib.h"

static void printSignal(uint32_t sig) {
  if (sig == SYS_SIG_VAL_HUP)
    sys_write(SYS_FILENO_STDOUT, "HUP\n", 4);
  if (sig == SYS_SIG_VAL_INT)
    sys_write(SYS_FILENO_STDOUT, "INT\n", 4);
  if (sig == SYS_SIG_VAL_PIPE)
    sys_write(SYS_FILENO_STDOUT, "PIPE\n", 5);
}

int64_t main(int64_t argc, const char *argv[], int64_t envc,
             const char *envp[]) {
  (void)argc;
  (void)argv;
  (void)envc;
  (void)envp;

  uint64_t signals =
      (1 << SYS_SIG_BIT_HUP) + (1 << SYS_SIG_BIT_INT) + (1 << SYS_SIG_BIT_PIPE);

  sys_rt_sigprocmask(SYS_SIG_BLOCK, &signals, 0, sizeof(signals));

  int64_t sigfd = sys_signalfd4(-1, &signals, sizeof(signals), 0);

  if (sigfd < 0) {
    return -1;
  }

  // Needs to be >= 32
  uint32_t signo[32];
  int64_t ret = -2;

  if (sys_read(sigfd, signo, sizeof(signo)) > 0) {
    printSignal(signo[0]);
    ret = signo[0];
  } else {
    sys_write(SYS_FILENO_STDOUT, "ERR\n", 4);
  }

  sys_close(sigfd);

  return ret;
}
