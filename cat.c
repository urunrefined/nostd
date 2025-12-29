#include "syslib.h"

static const char error[] = "Error";

static void printFile(uint64_t fd) {
  char buffer[4096];

  while (1) {
    int64_t ret = sys_read(fd, buffer, sizeof(buffer));

    if (ret == 0)
      break;

    if (ret > 0) {
      sys_write(SYS_FILENO_STDOUT, buffer, ret);
    } else {
      sys_write(SYS_FILENO_STDERR, error, sizeof(error) - 1);
    }
  }
}

int64_t main(int64_t argc, const char *argv[], int64_t envc,
             const char *envp[]) {
  (void)envc;
  (void)envp;

  if (argc < 1) {
    return 1;
  }

  argc--;
  argv++;

  if (!argc) {
    printFile(SYS_FILENO_STDIN);
  }

  while (argc) {
    int64_t fd = sys_open(argv[0], 0);

    if (fd >= 0) {
      printFile(fd);
      sys_close(fd);
    }

    argc--;
    argv++;
  }

  return 0;
}
