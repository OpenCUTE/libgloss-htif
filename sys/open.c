#include <errno.h>
#include "syscall.h"
#include <fcntl.h>
#ifndef AT_FDCWD
    #define AT_FDCWD -100
#endif
int _open(const char *name, int flags, int mode)
{
    return _openat(AT_FDCWD, name, flags, mode);
}
