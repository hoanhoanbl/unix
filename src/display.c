#include "fileinfo.h"

#include <stdio.h>

void print_attributes(const char *path, const struct stat *attributes)
{
    /* TODO(member-2): format permissions, owner/group, size and timestamps. */
    (void)attributes;
    printf("Path: %s\n", path);
    puts("Attribute display is not implemented yet.");
}
