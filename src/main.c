#include <stdio.h>

#include "system_info.h"

int main(void)
{
    struct SystemInfo info;

    if (system_info_get(&info) == -1) {
        perror("system_info_get");
        return 1;
    }

    printf("Linux System Explorer\n");
    printf("=====================\n");
    printf("System: %s\n", info.system);
    printf("Hostname: %s\n", info.hostname);
    printf("Kernel: %s\n", info.kernel_release);
    printf("Architecture: %s\n", info.architecture);

    return 0;
}
