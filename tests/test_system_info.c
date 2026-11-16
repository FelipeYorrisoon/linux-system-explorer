
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>

#include "system_info.h"

static int test_system_info_valid_pointer(void)
{
    struct SystemInfo info;
    struct utsname expected;

    if (uname(&expected) == -1) {
        perror("uname");
        return 1;
    }

    if (system_info_get(&info) != 0) {
        perror("system_info_get");
        return 1;
    }

    if (strcmp(info.system, expected.sysname) != 0 ||
        strcmp(info.hostname, expected.nodename) != 0 ||
        strcmp(info.kernel_release, expected.release) != 0 ||
        strcmp(info.architecture, expected.machine) != 0) {
        fprintf(stderr, "FAIL: system information does not match uname()\n");
        return 1;
    }

    printf("PASS: system_info_get() with valid pointer\n");
    return 0;
}

static int test_system_info_null_pointer(void)
{
    errno = 0;

    if (system_info_get(NULL) != -1) {
        fprintf(stderr, "FAIL: expected -1 for NULL pointer\n");
        return 1;
    }

    if (errno != EINVAL) {
        fprintf(stderr, "FAIL: expected errno EINVAL\n");
        return 1;
    }

    printf("PASS: system_info_get() with NULL pointer\n");
    return 0;
}

int main(void)
{
    int failures = 0;

    failures += test_system_info_valid_pointer();
    failures += test_system_info_null_pointer();

    if (failures > 0) {
        fprintf(stderr, "\n%d test(s) failed\n", failures);
        return 1;
    }

    printf("\nAll tests passed\n");
    return 0;
}
