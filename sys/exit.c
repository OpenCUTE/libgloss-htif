#include "syscall.h"
#include "htif.h"

// Forward declaration of platform-aware implementation
void sys_exit(int code) __attribute__ ((noreturn));

void __attribute__ ((noreturn)) _exit(int code)
{
    // Use platform-aware implementation
    sys_exit(code);
    __builtin_unreachable();
}
