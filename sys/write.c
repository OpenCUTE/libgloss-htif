#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include "syscall.h"

// Forward declaration of platform-aware implementation
ssize_t sys_write(int fd, const void *ptr, size_t len);

ssize_t _write(int fd, const void *ptr, size_t len)
{
    // Use platform-aware implementation instead of direct HTIF syscall
    return sys_write(fd, ptr, len);
}
