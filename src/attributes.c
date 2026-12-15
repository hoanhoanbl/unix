#include "fileinfo.h"

#include <errno.h>
#include <string.h>

int get_attributes(const char *path, struct stat *attributes, int follow_links)
{
    /* TODO(member-1, phase 1): follow_links ? stat() : lstat(); keep errno. */
    (void)path;
    (void)attributes;
    (void)follow_links;
    errno = ENOSYS;
    return -1;
}

const char *get_file_type(mode_t mode)
{
    /* TODO(member-1, phase 1): classify mode with the S_IS* macros. */
    (void)mode;
    return "Unknown (not implemented)";
}

void format_mode(mode_t mode, char out[FILEINFO_MODE_STRLEN])
{
    /*
     * TODO(member-1, phase 2): build the real string, including s/S/t/T.
     * Placeholder keeps the correct length so member 2 can align columns.
     */
    (void)mode;
    memcpy(out, "??????????", FILEINFO_MODE_STRLEN);
}

int get_link_target(const char *path, char *buf, size_t size)
{
    /* TODO(member-1, phase 2): readlink(), add '\0', detect truncation. */
    (void)path;
    if (size > 0) {
        buf[0] = '\0';
    }
    errno = ENOSYS;
    return -1;
}
