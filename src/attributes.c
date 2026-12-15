#include "fileinfo.h"

#include <errno.h>
#include <string.h>

int get_attributes(const char *path, struct stat *attributes, int follow_links)
{
    if (follow_links) {
        return stat(path, attributes);
    }
    return lstat(path, attributes);
}

const char *get_file_type(mode_t mode)
{
    if (S_ISREG(mode)) {
        return "Regular File";
    }
    if (S_ISDIR(mode)) {
        return "Directory";
    }
    if (S_ISLNK(mode)) {
        return "Symbolic Link";
    }
    if (S_ISFIFO(mode)) {
        return "Fifo File";
    }
    if (S_ISSOCK(mode)) {
        return "Socket";
    }
    if (S_ISCHR(mode)) {
        return "Character Device";
    }
    if (S_ISBLK(mode)) {
        return "Block Device";
    }
    return "Unknown";
}

void format_mode(mode_t mode, char out[FILEINFO_MODE_STRLEN])
{
    /*
     * TODO(member-1, PR#2): build the real string, including s/S/t/T.
     * Placeholder keeps the correct length so member 2 can align columns.
     */
    (void)mode;
    memcpy(out, "??????????", FILEINFO_MODE_STRLEN);
}

int get_link_target(const char *path, char *buf, size_t size)
{
    /* TODO(member-1, PR#2): readlink(), add '\0', detect truncation. */
    (void)path;
    if (size > 0) {
        buf[0] = '\0';
    }
    errno = ENOSYS;
    return -1;
}
