#include "fileinfo.h"

#include <errno.h>
#include <grp.h>
#include <inttypes.h>
#include <limits.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

/*
 * Format a device number as "major,minor" for the Device and Rdev lines.
 */
static void format_device(dev_t dev, char *buf, size_t size)
{
    snprintf(buf, size, "%ju,%ju",
             (uintmax_t)major(dev), (uintmax_t)minor(dev));
}

/*
 * Print one of the four timestamps in local time with nanosecond precision:
 * 2026-12-15 17:42:27.022218745 +0700
 */
static void print_timestamp(const char *label, const struct timespec *ts)
{
    struct tm tm;
    char date[64];
    char zone[16];

    if (localtime_r(&ts->tv_sec, &tm) == NULL ||
        strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", &tm) == 0 ||
        strftime(zone, sizeof(zone), "%z", &tm) == 0) {
        printf("%-8s (not available)\n", label);
        return;
    }

    printf("%-8s %s.%09ld %s\n", label, date, (long)ts->tv_nsec, zone);
}

/*
 * NetBSD marks an unavailable vnode attribute with VNOVAL (-1) in both the
 * seconds and nanoseconds fields. Zero (the Unix epoch) is a valid timestamp,
 * so do not treat it as missing.
 */
static int birth_time_available(const struct timespec *ts)
{
    return !(ts->tv_sec == (time_t)-1 && ts->tv_nsec == -1L);
}

void print_attributes(const char *path, const struct stat *attributes)
{
    char mode[FILEINFO_MODE_STRLEN];
    char sizebuf[64];
    char devbuf[64];
    struct passwd *pw;
    struct group *gr;
    const char *owner;
    const char *group;

    /* File: path, with the target appended for symbolic links. */
    if (S_ISLNK(attributes->st_mode)) {
        char target[PATH_MAX];

        if (get_link_target(path, target, sizeof(target)) == -1) {
            int saved_errno = errno;

            printf("%-8s %s -> (unreadable: %s)\n",
                   "File:", path, strerror(saved_errno));
        } else {
            printf("%-8s %s -> %s\n", "File:", path, target);
        }
    } else {
        printf("%-8s %s\n", "File:", path);
    }

    printf("%-8s %s\n", "Type:", get_file_type(attributes->st_mode));

    snprintf(sizebuf, sizeof(sizebuf), "%jd bytes",
             (intmax_t)attributes->st_size);
    printf("%-8s %-18s Blocks: %-10ju IO Block: %ju\n",
           "Size:", sizebuf,
           (uintmax_t)attributes->st_blocks,
           (uintmax_t)attributes->st_blksize);

    if (S_ISDIR(attributes->st_mode)) {
        puts("Note:    Size is the directory entry itself, not the total size of its contents");
    }

    format_device(attributes->st_dev, devbuf, sizeof(devbuf));
    printf("Device:  %-18s Inode:  %-11ju Links: %ju\n",
           devbuf,
           (uintmax_t)attributes->st_ino,
           (uintmax_t)attributes->st_nlink);

    if (S_ISCHR(attributes->st_mode) || S_ISBLK(attributes->st_mode)) {
        format_device(attributes->st_rdev, devbuf, sizeof(devbuf));
        printf("%-8s %s\n", "Rdev:", devbuf);
    }

    format_mode(attributes->st_mode, mode);
    printf("%-8s %s  (%04o)\n", "Mode:", mode,
           (unsigned int)(attributes->st_mode & 07777));

    pw = getpwuid(attributes->st_uid);
    owner = (pw != NULL && pw->pw_name != NULL) ? pw->pw_name : "(unknown)";
    printf("%-8s %s (%ju)\n", "Owner:", owner,
           (uintmax_t)attributes->st_uid);

    gr = getgrgid(attributes->st_gid);
    group = (gr != NULL && gr->gr_name != NULL) ? gr->gr_name : "(unknown)";
    printf("%-8s %s (%ju)\n", "Group:", group,
           (uintmax_t)attributes->st_gid);

    print_timestamp("Access:", &attributes->st_atim);
    print_timestamp("Modify:", &attributes->st_mtim);
    print_timestamp("Change:", &attributes->st_ctim);

    if (birth_time_available(&attributes->st_birthtim)) {
        print_timestamp("Birth:", &attributes->st_birthtim);
    } else {
        printf("%-8s (not available)\n", "Birth:");
    }
}
