#ifndef _FPGA_UART_H
#define _FPGA_UART_H

#include <stdint.h>
#include <stdarg.h>

/* UART 寄存器定义 (16550 兼容) */
#define UART_RBR  0x0u  // Receiver Buffer Register [Read]
#define UART_THR  0x0u  // Transmitter Holding Register [Write]
#define UART_IER  0x1u  // Interrupt Enable Register
#define UART_FCR  0x2u  // FIFO Control Register
#define UART_LCR  0x3u  // Line Control Register
#define UART_MCR  0x4u  // Modem Control Register
#define UART_LSR  0x5u  // Line Status Register
#define UART_MSR  0x6u  // Modem Status Register
#define UART_SCR  0x7u  // Scratch Register
#define UART_DLL  0x0u  // Divisor Latch Low (LCR.DLAB=1)
#define UART_DLM  0x1u  // Divisor Latch High (LCR.DLAB=1)

/* UART 基地址 - 与 hello_fpga.c 一致 */
#define UART_BASE  ((char *)(0x61200000 | 0x1000))  // 0x61201000

/* UART 核心函数 - 与 hello_fpga.c 保持一致 */
void fpga_uart_init(void);
void fpga_kputc(char c);
void fpga_kputs(const char *s);
void fpga_kgetc(char *c);

/* printf 支持 - 与 hello_fpga.c 保持一致 */
void fpga_kprintf(const char *fmt, ...);

#endif /* _FPGA_UART_H */
