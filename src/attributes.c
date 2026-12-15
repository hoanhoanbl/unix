#include "fileinfo.h"

#include <errno.h>

int get_attributes(const char *path, struct stat *attributes)
{
    /* TODO(member-1): replace this stub with lstat(path, attributes). */
    (void)path;
    (void)attributes;
    errno = ENOSYS;
    return -1;
}

const char *get_file_type(mode_t mode)
{
    /* TODO(member-1): classify mode with the S_IS* macros. */
    (void)mode;
    return "Unknown (not implemented)";
}
