#include "fileinfo.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define EXIT_USAGE 2

static void print_usage(FILE *out)
{
    fprintf(out, "usage: fileinfo [-L] path ...\n");
}

static void print_help(void)
{
    print_usage(stdout);
    puts("Display the attributes of files and directories.\n"
         "\n"
         "  -L          follow symbolic links (stat) instead of describing\n"
         "              the link itself (lstat, the default)\n"
         "  -h, --help  show this help and exit\n"
         "\n"
         "Exit status: 0 all paths succeeded, 1 at least one path failed,\n"
         "2 invalid usage.");
}

int main(int argc, char *argv[])
{
    struct stat attributes;
    int follow_links = 0;
    int failed = 0;
    int printed = 0;
    int opt;
    int i;

    /* getopt() has no long options, so recognise --help ourselves. */
    if (argc >= 2 && strcmp(argv[1], "--help") == 0) {
        print_help();
        return EXIT_SUCCESS;
    }

    while ((opt = getopt(argc, argv, "Lh")) != -1) {
        switch (opt) {
        case 'L':
            follow_links = 1;
            break;
        case 'h':
            print_help();
            return EXIT_SUCCESS;
        default:
            /* getopt() already reported the unknown option on stderr. */
            print_usage(stderr);
            return EXIT_USAGE;
        }
    }

    if (optind >= argc) {
        print_usage(stderr);
        return EXIT_USAGE;
    }

    for (i = optind; i < argc; i++) {
        if (get_attributes(argv[i], &attributes, follow_links) == -1) {
            int saved_errno = errno;

            fprintf(stderr, "fileinfo: %s: %s\n", argv[i],
                    strerror(saved_errno));
            failed = 1;
            continue;
        }

        /* A blank line separates the blocks of consecutive paths. */
        if (printed > 0) {
            putchar('\n');
        }
        print_attributes(argv[i], &attributes);
        printed++;
    }

    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
