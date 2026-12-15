#include "fileinfo.h"

#include <stdint.h>
#include <stdio.h>

/*
 * TODO(member-2): replace this debug output with the layout agreed in
 * TASKS.md ("Mẫu output đã chốt"). The raw lines below only exist so that
 * member 1 can check get_attributes() before the real display is ready.
 * Every line starting with "[stub]" must be gone before submission.
 */
void print_attributes(const char *path, const struct stat *attributes)
{
    char mode[FILEINFO_MODE_STRLEN];

    format_mode(attributes->st_mode, mode);
    printf("[stub] path:  %s\n", path);
    printf("[stub] type:  %s\n", get_file_type(attributes->st_mode));
    printf("[stub] mode:  %s (raw st_mode %lo)\n",
           mode, (unsigned long)attributes->st_mode);
    printf("[stub] size:  %jd\n", (intmax_t)attributes->st_size);
    printf("[stub] inode: %ju\n", (uintmax_t)attributes->st_ino);
}
