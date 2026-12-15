#include "fileinfo.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    struct stat attributes;

    /* TODO(member-3): finish CLI/help and integration checks in TASKS.md. */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (get_attributes(argv[1], &attributes) == -1) {
        int saved_errno = errno;
        fprintf(stderr, "%s: %s\n", argv[1], strerror(saved_errno));
        return EXIT_FAILURE;
    }

    print_attributes(argv[1], &attributes);
    return EXIT_SUCCESS;
}
