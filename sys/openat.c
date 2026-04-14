#include <errno.h>
#include "syscall.h"
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
int _openat(int dirfd, const char *name, int flags, int mode)
{
    size_t fn_size = strlen(name)+1;
    return SYSCALL7(SYS_openat, dirfd, (uintptr_t)name, fn_size, flags, mode, 0, 0);
}
