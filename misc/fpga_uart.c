#include "fpga_uart.h"
#include <stddef.h>
#include <stdbool.h>

/* UART 基地址指针 - 与 hello_fpga.c 一致 */
static volatile uint32_t *uart_base_ptr = (uint32_t *)(UART_BASE);

/* 发送一个字符 - 与 hello_fpga.c 完全一致 */
static void uart_send(uint8_t data)
{
    // wait until THR empty
    while (!(*(uart_base_ptr + UART_LSR) & 0x40u));
    *(uart_base_ptr + UART_THR) = data;
}

/* 接收一个字符 - 与 hello_fpga.c 完全一致 */
static char uart_receive(void)
{
    // wait until RBR full
    while (!(*(uart_base_ptr + UART_LSR) & 0x01u));
    return (char)*(uart_base_ptr + UART_RBR);
}

/* 初始化 */
void fpga_uart_init(void)
{
    // UART 已经由 FPGA bootloader 初始化
    // 这里可以添加额外的初始化逻辑
}

void fpga_kputc(char c)
{
    uart_send(c);
}

void fpga_kputs(const char *s)
{
    char c;
    for (; (c = *s) != '\0'; s++)
        fpga_kputc(c);
    fpga_kputc('\r');
    fpga_kputc('\n');
}

void fpga_kgetc(char *c)
{
    *c = uart_receive();
}

/* printf 实现 - 与 hello_fpga.c 完全一致 */
void fpga_kprintf(const char *fmt, ...)
{
    va_list vl;
    bool is_format, is_long, is_char;
    char c;

    va_start(vl, fmt);
    is_format = false;
    is_long = false;
    is_char = false;
    while ((c = *fmt++) != '\0') {
        if (is_format) {
            switch (c) {
            case 'l':
                is_long = true;
                continue;
            case 'h':
                is_char = true;
                continue;
            case 'x': {
                unsigned long n;
                long i;
                if (is_long) {
                    n = va_arg(vl, unsigned long);
                    i = (sizeof(unsigned long) << 3) - 4;
                } else {
                    n = va_arg(vl, unsigned int);
                    i = is_char ? 4 : (sizeof(unsigned int) << 3) - 4;
                }
                for (; i >= 0; i -= 4) {
                    long d;
                    d = (n >> i) & 0xF;
                    fpga_kputc(d < 10 ? '0' + d : 'a' + d - 10);
                }
                break;
            }
            case 's': {
                const char *s = va_arg(vl, const char *);
                char c;
                for (; (c = *s) != '\0'; s++)
                    fpga_kputc(c);
                break;
            }
            case 'c':
                fpga_kputc(va_arg(vl, int));
                break;
            case 'd': {
                long n = is_long ? va_arg(vl, long) : va_arg(vl, int);
                if (n < 0) {
                    fpga_kputc('-');
                    n = -n;
                }
                // 简单的十进制输出
                if (n == 0) {
                    fpga_kputc('0');
                } else {
                    char buf[20];
                    int i = 0;
                    while (n > 0) {
                        buf[i++] = '0' + (n % 10);
                        n /= 10;
                    }
                    while (i > 0) {
                        fpga_kputc(buf[--i]);
                    }
                }
                break;
            }
            }
            is_format = false;
            is_long = false;
            is_char = false;
        } else if (c == '%') {
            is_format = true;
        } else {
            fpga_kputc(c);
        }
    }
    va_end(vl);
}
