#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include "syscall.h"

// Forward declaration of platform-aware implementation
ssize_t sys_read(int fd, void *ptr, size_t len);

ssize_t _read(int fd, void *ptr, size_t len)
{
    // Use platform-aware implementation
    return sys_read(fd, ptr, len);
}
