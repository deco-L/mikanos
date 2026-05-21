#include <errno.h>
#include <sys/types.h>

void _exit(void) {
  while (1) __asm__("hlt");
}

caddr_t program_break, program_break_end;

caddr_t sbrk(int incr) {
  if (program_break == 0 || program_break + incr >= program_break_end) {
    errno = ENOMEM;
    return (caddr_t)-1;
  }

  caddr_t prev_break = program_break;
  program_break += incr;
  return prev_break;
}

int getpid(void) {
  return 1;
}

int kill(int pid, int sig) {
  errno = EINVAL;
  return -1;
}
int close(int fd) {
  errno = EBADF;
  return -1;
}

int lseek(int fd, int offset, int whence) {
  errno = EBADF;
  return -1;
}

int read(int fd, void* buf, int count) {
  errno = EBADF;
  return -1;
}

int write(int fd, const void* buf, int count) {
  errno = EBADF;
  return -1;
}

int fstat(int fd, void* st) {
  errno = EBADF;
  return -1;
}

int isatty(int fd) {
  errno = EBADF;
  return 0;
}
