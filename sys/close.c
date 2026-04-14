#include <errno.h>
#include "syscall.h"

int _close(int file)
{
    return SYSCALL1(SYS_close, file);
}
