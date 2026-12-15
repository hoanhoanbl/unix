#ifndef FILEINFO_H
#define FILEINFO_H

#include <sys/types.h>
#include <sys/stat.h>

/* Member 1: return 0 on success, -1 on failure and preserve/set errno. */
int get_attributes(const char *path, struct stat *attributes);

/* Member 1: return a static description; the caller must not free it. */
const char *get_file_type(mode_t mode);

/* Member 2: display metadata already obtained by get_attributes(). */
void print_attributes(const char *path, const struct stat *attributes);

#endif
