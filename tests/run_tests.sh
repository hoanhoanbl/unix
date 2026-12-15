#!/bin/sh
# Automated acceptance tests. Member 3 owns this file (see TASKS.md).
# Usage: sh tests/run_tests.sh ./fileinfo   (or: make check)

BIN=${1:-./fileinfo}

if [ ! -x "$BIN" ]; then
    echo "run_tests: $BIN not found, run make first" >&2
    exit 2
fi

WORK=$(mktemp -d /tmp/fileinfo-test.XXXXXX) || exit 2
trap 'chmod -R u+rwx "$WORK" 2>/dev/null; rm -rf "$WORK"' EXIT INT TERM

# TODO(member-3):
#  1. Create fixtures in "$WORK" for every case in tests/README.md.
#  2. Run "$BIN" on each fixture and compare each field with
#     stat -f '...' (formats listed in tests/README.md).
#  3. Print PASS/FAIL per case and a summary line.
#  4. Exit 0 only when every case passes.

echo "run_tests: no test cases yet (TODO member 3)" >&2
exit 1
