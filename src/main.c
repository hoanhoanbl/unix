#include "fileinfo.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    struct stat attributes;

    /*
     * TODO(member-3): getopt() for -L and -h, manual check for --help,
     * several paths, exit codes 0/1/2 and messages as agreed in TASKS.md.
     * This minimal version only accepts one path and never follows links.
     */
    if (argc != 2) {
        fprintf(stderr, "usage: fileinfo path\n");
        return 2;
    }

    if (get_attributes(argv[1], &attributes, 0) == -1) {
        int saved_errno = errno;
        fprintf(stderr, "fileinfo: %s: %s\n", argv[1], strerror(saved_errno));
        return EXIT_FAILURE;
    }

    print_attributes(argv[1], &attributes);
    return EXIT_SUCCESS;
}
