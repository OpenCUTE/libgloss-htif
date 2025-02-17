#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include "syscall.h"

ssize_t _read(int file, void *ptr, size_t len)
{
    return SYSCALL3(SYS_read, file, (uintptr_t)ptr, len);
}
