#ifndef FILEINFO_H
#define FILEINFO_H

/*
 * Shared contract for the three members. Change it only after all three
 * agree (see TASKS.md, "Giao diện dùng chung").
 */

#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>

/* Size of the buffer for format_mode(): 10 characters + '\0'. */
#define FILEINFO_MODE_STRLEN 11

/* ---------------- Member 1: src/attributes.c ---------------- */

/*
 * Fill *attributes for path. follow_links == 0 uses lstat() (default),
 * follow_links != 0 uses stat() (option -L).
 * Return 0 on success; -1 on failure with errno kept from the system call.
 * Must not print anything.
 */
int get_attributes(const char *path, struct stat *attributes, int follow_links);

/*
 * Return a static, human-readable type name ("Regular File", "Directory",
 * ...). The caller must not modify or free it.
 */
const char *get_file_type(mode_t mode);

/*
 * Write the symbolic mode, e.g. "-rwsr-xr-t", into out (always 10
 * characters + '\0'), including the s/S/t/T special bits.
 */
void format_mode(mode_t mode, char out[FILEINFO_MODE_STRLEN]);

/*
 * Read the target of the symbolic link path into buf (always
 * '\0'-terminated when size > 0). Return the target length on success;
 * -1 on failure with errno set (ENAMETOOLONG if buf is too small).
 */
int get_link_target(const char *path, char *buf, size_t size);

/* ---------------- Member 2: src/display.c ---------------- */

/*
 * Print the metadata already obtained by get_attributes(), using the
 * layout agreed in TASKS.md. Must not call stat()/lstat() again.
 */
void print_attributes(const char *path, const struct stat *attributes);

#endif
