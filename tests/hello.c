#include <stdio.h>
#include <stdint.h>
#include "platform.h"

int main(int argc, char *argv[])
{
    int i;

    printf("Hello world\n");
    printf("Platform: %lu (0x%lx)\n", (unsigned long)platform, (unsigned long)platform);
    printf("Platform Name: %s\n", platform_name());
    printf("Is FPGA: %s\n", platform_is_fpga() ? "Yes" : "No");
    printf("Is Sim: %s\n", platform_is_sim() ? "Yes" : "No");

	// printf()

    for (i = 0; i < argc; i++) {
        printf("argv[%d]: %p %s\n", i, (void *)(argv + i), argv[i]);
    }
    return 0;
}
