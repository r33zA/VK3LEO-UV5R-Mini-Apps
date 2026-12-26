#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT HUP INT TERM
${CC:-cc} -std=c11 -Wall -Wextra -Werror -pedantic -Itests/morse-light tests/morse-light/host_test.c -o "$bin"
"$bin"
