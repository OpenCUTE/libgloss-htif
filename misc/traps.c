#include <stdint.h>
#include "syscall.h"
#include "platform.h"
#include "fpga_uart.h"

/* Trap 原因描述 */
static const char *trap_cause_names[] = {
    "trap_user_ecall",
    "trap_breakpoint",
    "trap_illegal_instruction",
};

/* 增强 trap 处理器，支持 UART 输出 */
void __attribute__((weak)) handle_trap(
    uintptr_t epc, uintptr_t cause, uintptr_t tval, uintptr_t regs[32])
{
    /* 提取异常码 */
    int code = cause & ((1UL << ((sizeof(int)<<3)-1)) - 1);
    code = ((intptr_t)cause < 0) ? -code : code;

    /* 如果是 FPGA 平台，输出详细的 trap 信息 */
    if (platform_is_fpga()) {
        fpga_kprintf("\r\n\r\n=== TRAP OCCURRED ===\r\n");
        fpga_kprintf("Platform: %s\r\n", platform_name());
        fpga_kprintf("EPC:     0x%016lx\r\n", epc);
        fpga_kprintf("Cause:   %d\r\n", code);

        // 输出原因名称
        if (code >= 0 && code < 16) {
            fpga_kprintf("         (%s)\r\n", trap_cause_names[code]);
        }

        fpga_kprintf("TVAL:    0x%016lx\r\n", tval);

        fpga_kprintf("\r\nRegisters:\r\n");
        for (int i = 0; i < 32; i += 4) {
            fpga_kprintf("  x%2d=%016lx  x%2d=%016lx  x%2d=%016lx  x%2d=%016lx\r\n",
                        i, regs[i], i+1, regs[i+1], i+2, regs[i+2], i+3, regs[i+3]);
        }
        fpga_kprintf("====================\r\n\r\n");
    } else {
        // Spike/Verilator 平台：使用 HTIF 输出
        // 保持原有的简单输出（实际上会通过 _exit 调用 HTIF）
    }

    /* 调用退出 */
    _exit(code);
    __builtin_unreachable();
}
