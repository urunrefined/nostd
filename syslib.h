#pragma once

#define int64_t long
#define uint64_t unsigned long

#define int32_t int
#define uint32_t unsigned int

#define SYS_FILENO_STDIN 0
#define SYS_FILENO_STDOUT 1
#define SYS_FILENO_STDERR 2

#define SYS_FILE_MODE_RDONLY 0
#define SYS_FILE_MODE_WRONLY 1
#define SYS_FILE_MODE_RDWR 2

#define SYS_O_NONBLOCK 00004000
#define SYS_O_CLOEXEC 02000000

#define SYS_SIG_BLOCK 0
#define SYS_SIG_UNBLOCK 1
#define SYS_SIG_SETMASK 2

#define SYS_SIG_BIT_HUP 0
#define SYS_SIG_BIT_INT 1
#define SYS_SIG_BIT_PIPE 12

#define SYS_SIG_VAL_HUP (SYS_SIG_BIT_HUP + 1)
#define SYS_SIG_VAL_INT (SYS_SIG_BIT_INT + 1)
#define SYS_SIG_VAL_PIPE (SYS_SIG_BIT_PIPE + 1)

int64_t sys_open(const char *filename, int64_t mode);
int64_t sys_read(uint64_t fd, void *buffer, uint64_t bufferSize);
int64_t sys_write(uint64_t fd, const void *buffer, uint64_t bufferSize);
int64_t sys_close(uint64_t fd);
int64_t sys_signalfd4(int64_t fd, uint64_t *sigmask, uint64_t maskSize, uint64_t flags);
int64_t sys_rt_sigprocmask(uint64_t how, uint64_t *inSet, uint64_t *outSet, uint64_t setSize);
