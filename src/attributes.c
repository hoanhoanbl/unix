#include "fileinfo.h"

#include <errno.h>
#include <limits.h>
#include <unistd.h>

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
    out[0] = '?';
    if (S_ISREG(mode)) out[0] = '-';
    else if (S_ISDIR(mode)) out[0] = 'd';
    else if (S_ISLNK(mode)) out[0] = 'l';
    else if (S_ISFIFO(mode)) out[0] = 'p';
    else if (S_ISSOCK(mode)) out[0] = 's';
    else if (S_ISCHR(mode)) out[0] = 'c';
    else if (S_ISBLK(mode)) out[0] = 'b';

    out[1] = (mode & S_IRUSR) ? 'r' : '-';
    out[2] = (mode & S_IWUSR) ? 'w' : '-';
    out[3] = (mode & S_IXUSR) ? 'x' : '-';
    out[4] = (mode & S_IRGRP) ? 'r' : '-';
    out[5] = (mode & S_IWGRP) ? 'w' : '-';
    out[6] = (mode & S_IXGRP) ? 'x' : '-';
    out[7] = (mode & S_IROTH) ? 'r' : '-';
    out[8] = (mode & S_IWOTH) ? 'w' : '-';
    out[9] = (mode & S_IXOTH) ? 'x' : '-';
    out[10] = '\0';

    if (mode & S_ISUID) {
        out[3] = (mode & S_IXUSR) ? 's' : 'S';
    }
    if (mode & S_ISGID) {
        out[6] = (mode & S_IXGRP) ? 's' : 'S';
    }
    if (mode & S_ISVTX) {
        out[9] = (mode & S_IXOTH) ? 't' : 'T';
    }
}

int get_link_target(const char *path, char *buf, size_t size)
{
    ssize_t length;

    if (size == 0) {
        errno = ENAMETOOLONG;
        return -1;
    }
    buf[0] = '\0';
    length = readlink(path, buf, size);
    if (length == -1) {
        return -1;
    }
    if ((size_t)length >= size || length > INT_MAX) {
        buf[size - 1] = '\0';
        errno = ENAMETOOLONG;
        return -1;
    }
    buf[length] = '\0';
    return (int)length;
}
