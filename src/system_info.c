#include "system_info.h"

#include <errno.h>
#include <stdio.h>
#include <sys/utsname.h>

int system_info_get(struct SystemInfo *info)
{
    if (info == NULL) {
        errno = EINVAL;
        return -1;
    }

    struct utsname system = {0};

    if (uname(&system) == -1) {
        return -1;
    }

    snprintf(info->system, sizeof(info->system), "%s", system.sysname);
    snprintf(info->hostname, sizeof(info->hostname), "%s", system.nodename);
    snprintf(info->kernel_release, sizeof(info->kernel_release), "%s", system.release);
    snprintf(info->architecture, sizeof(info->architecture), "%s", system.machine);

    return 0;
}
