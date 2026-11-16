#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H

#define SYSTEM_INFO_FIELD_SIZE 256

struct SystemInfo {
    char system[SYSTEM_INFO_FIELD_SIZE];
    char hostname[SYSTEM_INFO_FIELD_SIZE];
    char kernel_release[SYSTEM_INFO_FIELD_SIZE];
    char architecture[SYSTEM_INFO_FIELD_SIZE];
};

int system_info_get(struct SystemInfo *info);

#endif
