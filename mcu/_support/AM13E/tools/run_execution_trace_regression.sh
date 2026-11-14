#!/usr/bin/env bash
set -euo pipefail
repo=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../../.." && pwd)
cd "$repo"
out=$(mktemp -d /tmp/e62-exec-trace.XXXXXX)
trap 'rm -rf "$out"' EXIT
cc -std=c11 -O2 -Wall -Wextra -Werror -Wpedantic -fsanitize=undefined -fno-sanitize-recover=all -DAM13E_SIM_ONLY_EXECUTION_TRACE=1 -DAM13E_SIM_ONLY_BOARD_PROFILE=1 -DE62_EXEC_TRACE_UNIT=1 -Imcu/AM13E/hal mcu/AM13E/hal/execution_trace.c mcu/_support/AM13E/tests/hal/execution_trace_host_test.c -o "$out/trace"
"$out/trace"
