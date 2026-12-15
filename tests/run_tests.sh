#!/bin/sh
# Automated acceptance tests for fileinfo. Member 3 owns this file.
#
# Usage: sh tests/run_tests.sh ./fileinfo      (or: make check)
#
# Every case creates its own fixtures in a temporary directory, runs
# fileinfo and compares each field with what NetBSD's stat(1) reports.
# Exit status: 0 = all cases passed, 1 = at least one failed, 2 = setup error.
# Case numbers match the table in tests/README.md.

BIN=${1:-./fileinfo}

if [ ! -x "$BIN" ]; then
    echo "run_tests: $BIN not found, run make first" >&2
    exit 2
fi
BIN=$(cd "$(dirname "$BIN")" && pwd)/$(basename "$BIN")

WORK=$(mktemp -d /tmp/fileinfo-test.XXXXXX) || exit 2
BIGDIR=
trap 'cd /; chmod -R u+rwx "$WORK" 2>/dev/null; rm -rf "$WORK"; [ -n "$BIGDIR" ] && rm -rf "$BIGDIR"' EXIT
trap 'exit 2' INT TERM
cd "$WORK" || exit 2

OUT=$WORK/.out
ERR=$WORK/.err
PASS=0
FAIL=0
SKIP=0
ERRS=
IS_ROOT=0
[ "$(id -u)" = 0 ] && IS_ROOT=1

# ---------------------------------------------------------------- helpers

# run [args...]: run fileinfo, keep stdout/stderr in files and status in RC.
run() {
    "$BIN" "$@" >"$OUT" 2>"$ERR"
    RC=$?
}

# expect LABEL EXPECTED ACTUAL: record a mismatch for the current case.
expect() {
    if [ "$2" != "$3" ]; then
        ERRS="$ERRS
        $1: expected [$2] got [$3]"
    fi
}

# end_case NAME: report the current case and reset the error list.
end_case() {
    if [ -z "$ERRS" ]; then
        PASS=$((PASS + 1))
        printf 'PASS  %s\n' "$1"
    else
        FAIL=$((FAIL + 1))
        printf 'FAIL  %s%s\n' "$1" "$ERRS"
    fi
    ERRS=
}

skip_case() {
    SKIP=$((SKIP + 1))
    printf 'SKIP  %s (%s)\n' "$1" "$2"
}

# Fields of the first block in $OUT (layout in TASKS.md "Mẫu output đã chốt").
f_line()   { sed -n "s/^$1:[[:space:]]*//p" "$OUT" | head -n 1; }
f_size()   { sed -n 's/^Size:[[:space:]]*\([0-9][0-9]*\) bytes.*/\1/p' "$OUT" | head -n 1; }
f_blocks() { sed -n 's/^Size:.*bytes[[:space:]][[:space:]]*Blocks:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$OUT" | head -n 1; }
f_ioblk()  { sed -n 's/^Size:.*IO Block:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$OUT" | head -n 1; }
f_device() { sed -n 's/^Device:[[:space:]]*\([0-9][0-9]*,[0-9][0-9]*\).*/\1/p' "$OUT" | head -n 1; }
f_inode()  { sed -n 's/^Device:.*[0-9][[:space:]][[:space:]]*Inode:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$OUT" | head -n 1; }
f_links()  { sed -n 's/^Device:.*[0-9][[:space:]][[:space:]]*Links:[[:space:]]*\([0-9][0-9]*\).*/\1/p' "$OUT" | head -n 1; }
f_modestr() { sed -n 's/^Mode:[[:space:]]*\([^ ]*\).*/\1/p' "$OUT" | head -n 1; }
f_modeoct() { sed -n 's/^Mode:.*(\([0-7]*\)).*/\1/p' "$OUT" | head -n 1; }

# check_file NAME PATH [-L]: run fileinfo on PATH and compare every field
# with stat(1). The times are compared to the nanosecond with "stat -x".
check_file() {
    cf_name=$1
    cf_path=$2
    cf_L=$3
    ERRS=

    # Snapshot the times first: reading a symbolic link (readlink) updates its
    # atime, so asking stat -f %Y before this would change what we compare.
    cf_times=$(stat $cf_L -x -- "$cf_path")

    run $cf_L -- "$cf_path"
    expect "exit status" 0 "$RC"
    expect "stderr" "" "$(cat "$ERR")"

    cf_type=$(stat $cf_L -f %HT -- "$cf_path")
    expect "Type" "$cf_type" "$(f_line Type)"

    cf_file=$cf_path
    if [ "$cf_type" = "Symbolic Link" ]; then
        cf_file="$cf_path -> $(stat $cf_L -f %Y -- "$cf_path")"
    fi
    expect "File" "$cf_file" "$(f_line File)"

    expect "Size" "$(stat $cf_L -f %z -- "$cf_path")" "$(f_size)"
    expect "Blocks" "$(stat $cf_L -f %b -- "$cf_path")" "$(f_blocks)"
    expect "IO Block" "$(stat $cf_L -f %k -- "$cf_path")" "$(f_ioblk)"
    expect "Device" "$(stat $cf_L -f '%Hd,%Ld' -- "$cf_path")" "$(f_device)"
    expect "Inode" "$(stat $cf_L -f %i -- "$cf_path")" "$(f_inode)"
    expect "Links" "$(stat $cf_L -f %l -- "$cf_path")" "$(f_links)"
    expect "Mode (symbolic)" "$(stat $cf_L -f %Sp -- "$cf_path")" "$(f_modestr)"
    expect "Mode (octal)" "$(stat $cf_L -f %p -- "$cf_path" | sed 's/.*\(....\)$/\1/')" "$(f_modeoct)"
    expect "Owner" "$(stat $cf_L -f '%Su (%u)' -- "$cf_path")" "$(f_line Owner)"
    expect "Group" "$(stat $cf_L -f '%Sg (%g)' -- "$cf_path")" "$(f_line Group)"

    for cf_t in Access Modify Change Birth; do
        cf_want=$(printf '%s\n' "$cf_times" | sed -n "s/^[[:space:]]*$cf_t:[[:space:]]*//p")
        expect "$cf_t" "$cf_want" "$(f_line $cf_t)"
    done

    case $cf_type in
    "Character Device" | "Block Device")
        expect "Rdev" "$(stat $cf_L -f '%Hr,%Lr' -- "$cf_path")" "$(f_line Rdev)"
        ;;
    *)
        expect "Rdev line absent" 0 "$(grep -c '^Rdev:' "$OUT")"
        ;;
    esac

    if [ "$cf_type" = "Directory" ]; then
        expect "Note line (directory size)" 1 "$(grep -c '^Note:.*directory' "$OUT")"
    fi

    end_case "$cf_name"
}

# ------------------------------------------------------------ 01-03 CLI

run
expect "exit status" 2 "$RC"
expect "stdout empty" "" "$(cat "$OUT")"
expect "usage on stderr" 1 "$(grep -c '^usage: ' "$ERR")"
end_case "01 no arguments"

run -x plain
expect "exit status" 2 "$RC"
expect "usage on stderr" 1 "$(grep -c '^usage: ' "$ERR")"
end_case "02 unknown option"

run -L
expect "exit status (option without path)" 2 "$RC"
end_case "02b option without a path"

for h in -h --help; do
    run $h
    expect "exit status" 0 "$RC"
    expect "usage on stdout" 1 "$(grep -c '^usage: ' "$OUT")"
    expect "stderr empty" "" "$(cat "$ERR")"
    end_case "03 $h"
done

# ------------------------------------------------- fixtures for the cases

echo hello > plain
: > empty
mkdir dir
: > .hidden
: > "has space"
: > "tệp thử"
: > ./-dash
ln plain hard
ln -s plain link-file
ln -s dir link-dir
ln -s no-such-target broken
mkfifo fifo
touch -t 202001020304.05 old
mkdir noperm
: > noperm/inside
: > noread
chmod 000 noread

# ------------------------------------------------------- 04-10 plain cases

check_file "04 regular file" plain
check_file "05 empty file" empty
check_file "06 directory" dir
check_file "07a name with spaces" "has space"
check_file "07b Vietnamese name" "tệp thử"
check_file "08a relative path" ./plain
check_file "08b absolute path" "$WORK/plain"
check_file "08c dot" .
check_file "09 hidden file" .hidden
check_file "10 path starting with a dash (after --)" ./-dash
check_file "27 old timestamps (nanoseconds)" old

# ---------------------------------------------------------------- 11-13

run missing
expect "exit status" 1 "$RC"
expect "stdout empty" "" "$(cat "$OUT")"
expect "message" "fileinfo: missing: No such file or directory" "$(cat "$ERR")"
end_case "11 missing path"

if [ "$IS_ROOT" = 1 ]; then
    skip_case "12 parent without search permission" "running as root"
else
    chmod 600 noperm
    run noperm/inside
    expect "exit status" 1 "$RC"
    expect "stdout empty" "" "$(cat "$OUT")"
    expect "message" "fileinfo: noperm/inside: Permission denied" "$(cat "$ERR")"
    chmod 700 noperm
    end_case "12 parent without search permission"
fi

check_file "13 file without read permission" noread

# ---------------------------------------------------------------- 14-17

check_file "14a symlink to file" link-file
check_file "14b symlink to directory" link-dir
check_file "15 broken symlink" broken
check_file "16a -L symlink to file" link-file -L
check_file "16b -L symlink to directory" link-dir -L

run -L broken
expect "exit status" 1 "$RC"
expect "stdout empty" "" "$(cat "$OUT")"
expect "message" "fileinfo: broken: No such file or directory" "$(cat "$ERR")"
end_case "17 -L broken symlink"

# ------------------------------------------------------------------- 18

check_file "18a hard link (original)" plain
check_file "18b hard link (second name)" hard
run plain
h_inode_a=$(f_inode)
h_dev_a=$(f_device)
run hard
expect "same inode" "$h_inode_a" "$(f_inode)"
expect "same device" "$h_dev_a" "$(f_device)"
expect "Links is 2" 2 "$(f_links)"
end_case "18c hard link shares inode/device, Links 2"

# ------------------------------------------------------------------- 19

# mode:expected symbolic string. NetBSD refuses the sticky bit on regular files
# for ordinary users, so 1xxx is tested on directories. A mode the system does
# not give is skipped rather than failed.
for spec in 4755:-rwsr-xr-x 2755:-rwxr-sr-x 4644:-rwSr--r-- 2644:-rw-r-Sr-- \
            1777:drwxrwxrwt 1666:drw-rw-rwT; do
    sb_mode=${spec%%:*}
    sb_want=${spec#*:}
    sb_name=special-$sb_mode
    case $sb_want in
    d*) mkdir "$sb_name" ;;
    *)  : > "$sb_name" ;;
    esac
    chmod "$sb_mode" "$sb_name" 2>/dev/null
    if [ "$(stat -f %Sp -- "$sb_name")" != "$sb_want" ]; then
        skip_case "19 special bits $sb_mode" "chmod did not give $sb_want"
        continue
    fi
    check_file "19 special bits $sb_mode ($sb_want)" "$sb_name"
    run -- "$sb_name"
    ERRS=
    expect "symbolic mode" "$sb_want" "$(f_modestr)"
    expect "octal mode" "$sb_mode" "$(f_modeoct)"
    end_case "19 literal mode $sb_mode"
done

# ---------------------------------------------------------------- 20-23

check_file "20 FIFO" fifo

if [ -S /var/run/log ]; then
    check_file "21 socket (/var/run/log)" /var/run/log
else
    skip_case "21 socket" "/var/run/log not found"
fi

check_file "22 character device (/dev/null)" /dev/null

blk=$(ls -l /dev 2>/dev/null | awk '/^b/ { print "/dev/" $NF; exit }')
if [ -n "$blk" ]; then
    check_file "23 block device ($blk)" "$blk"
else
    skip_case "23 block device" "none found in /dev"
fi

# ------------------------------------------------------------------- 24

# /tmp is a small tmpfs on NetBSD and cannot hold a file this large, so the
# sparse file goes in the home directory (a normal disk filesystem).
BIGDIR=$(mktemp -d "${HOME:-/var/tmp}/fileinfo-big.XXXXXX" 2>/dev/null)
if [ -n "$BIGDIR" ] && dd if=/dev/zero of="$BIGDIR/big" bs=1 count=1 seek=5368709120 2>/dev/null; then
    check_file "24a large sparse file" "$BIGDIR/big"
    run "$BIGDIR/big"
    ERRS=
    expect "Size above 4 GiB" 5368709121 "$(f_size)"
    end_case "24b size 5368709121 printed without overflow"
else
    skip_case "24 large file" "could not create a sparse file in $HOME"
fi
[ -n "$BIGDIR" ] && rm -rf "$BIGDIR"

# ------------------------------------------------------------------- 25

run plain missing dir
expect "exit status" 1 "$RC"
expect "File lines on stdout" 2 "$(grep -c '^File:' "$OUT")"
expect "blank line between blocks" 1 "$(grep -c '^$' "$OUT")"
expect "message" "fileinfo: missing: No such file or directory" "$(cat "$ERR")"
end_case "25 several paths, one fails"

run plain dir
expect "exit status" 0 "$RC"
expect "File lines on stdout" 2 "$(grep -c '^File:' "$OUT")"
end_case "25b several paths, all succeed"

# ------------------------------------------------------------------- 26

skip_case "26 owner without a name" "needs root to chown; test by hand (tests/README.md)"

# --------------------------------------------------------------- summary

echo
printf 'passed %d, failed %d, skipped %d\n' "$PASS" "$FAIL" "$SKIP"
[ "$FAIL" -eq 0 ] && [ "$PASS" -gt 0 ]
