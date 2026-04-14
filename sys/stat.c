#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
#include "syscall.h"
int _stat(const char *file, struct stat *st)
{
    return SYSCALL2(SYS_lstat, (uintptr_t)file, (uintptr_t)st);
}
