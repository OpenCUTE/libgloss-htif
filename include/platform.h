#ifndef _PLATFORM_H
#define _PLATFORM_H

#include <stdint.h>

/* 平台类型定义 - 与 loadarch 工具协调 */
#define PLATFORM_SPIKE                  0  // Spike 仿真器（默认）
#define PLATFORM_VERILATOR              1  // Verilator 仿真
#define PLATFORM_FPGA_XDMA              2  // XDMA FPGA 平台（未实现）
#define PLATFORM_YJP_VCU118_FPGA_XDMA   3  // YJP VCU118 FPGA XDMA 平台（已实现）
#define PLATFORM_UNKNOWN                0xFF

/* 全局 platform 变量声明（在 .htif 段中） */
extern volatile uint64_t platform;

/* 内联函数：快速判断平台类型（零开销） */
static inline int platform_is_fpga(void)
{
    return platform >= PLATFORM_FPGA_XDMA;
}

static inline int platform_is_sim(void)
{
    return platform < PLATFORM_FPGA_XDMA;
}

static inline const char* platform_name(void)
{
    switch (platform) {
        case PLATFORM_SPIKE:                return "Spike";
        case PLATFORM_VERILATOR:            return "Verilator";
        case PLATFORM_FPGA_XDMA:            return "FPGA-XDMA";
        case PLATFORM_YJP_VCU118_FPGA_XDMA: return "VCU118-FPGA";
        default:                            return "Unknown";
    }
}

#endif /* _PLATFORM_H */
