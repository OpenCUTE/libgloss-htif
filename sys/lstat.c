#include <errno.h>
#include <sys/stat.h>
#include "syscall.h"

int _lstat(const char *file, struct stat *st)
{
    return SYSCALL2(SYS_lstat, (uintptr_t)file, (uintptr_t)st);
}
