#include "platform.h"
#include "htif.h"
#include "fpga_uart.h"
#include "syscall.h"
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>

/* Spike/Verilator 实现 (HTIF) */
static ssize_t htif_write(int fd, const void *ptr, size_t len)
{
    return SYSCALL3(SYS_write, fd, (uintptr_t)ptr, len);
}

static ssize_t htif_read(int fd, void *ptr, size_t len)
{
    return SYSCALL3(SYS_read, fd, (uintptr_t)ptr, len);
}

static void htif_exit(int code)
{
    uint64_t cmd = HTIF_TOHOST(0, 0, (code << 1) | 0x1);
    for (;;) {
        fromhost = 0;
        tohost = cmd;
    }
}

/* FPGA UART 实现 */
static ssize_t uart_write(int fd, const void *ptr, size_t len)
{
    if (fd == STDOUT_FILENO || fd == STDERR_FILENO) {
        const char *p = (const char *)ptr;
        for (size_t i = 0; i < len; i++) {
            fpga_kputc(p[i]);
        }
        return len;
    }
    errno = EBADF;
    return -1;
}

static ssize_t uart_read(int fd, void *ptr, size_t len)
{
    if (fd == STDIN_FILENO) {
        char *p = (char *)ptr;
        for (size_t i = 0; i < len; i++) {
            fpga_kgetc(&p[i]);
        }
        return len;
    }
    errno = EBADF;
    return -1;
}

static void uart_exit(int code)
{
    fpga_kprintf("Exiting with code %d\r\n", code);
    fpga_kputs("Halting...");
    for (;;) {
        __asm__ volatile("wfi");
    }
}

/* 分发函数 - 使用 switch-case */
ssize_t sys_write(int fd, const void *ptr, size_t len)
{
    switch (platform) {
        case PLATFORM_SPIKE:
        case PLATFORM_VERILATOR:
            return htif_write(fd, ptr, len);

        case PLATFORM_YJP_VCU118_FPGA_XDMA:
            return uart_write(fd, ptr, len);

        case PLATFORM_FPGA_XDMA:
        default:
            errno = ENOSYS;
            return -1;
    }
}

ssize_t sys_read(int fd, void *ptr, size_t len)
{
    switch (platform) {
        case PLATFORM_SPIKE:
        case PLATFORM_VERILATOR:
            return htif_read(fd, ptr, len);

        case PLATFORM_YJP_VCU118_FPGA_XDMA:
            return uart_read(fd, ptr, len);

        case PLATFORM_FPGA_XDMA:
        default:
            errno = ENOSYS;
            return -1;
    }
}

void sys_exit(int code)
{
    switch (platform) {
        case PLATFORM_SPIKE:
        case PLATFORM_VERILATOR:
            htif_exit(code);

        case PLATFORM_YJP_VCU118_FPGA_XDMA:
            uart_exit(code);

        case PLATFORM_FPGA_XDMA:
        default:
            for (;;) {
                __asm__ volatile("wfi");
            }
    }
    __builtin_unreachable();
}
