#!/usr/bin/env bash
# Shared Wine executable with isolated TH123-owned prefix and lock.
set -euo pipefail

repo_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
wine_prefix=${TH123_WINEPREFIX:-$repo_root/.tools/wine-msvc8}

if [[ $# -lt 1 ]]; then
  echo "usage: $0 COMMAND [ARG...]" >&2
  exit 2
fi
mkdir -p "$wine_prefix"
wine_cpu=$(python3 -c 'import os; print(min(os.sched_getaffinity(0)))')
exec flock --close "$repo_root/.tools/heavy-tool.lock" nice -n 10 taskset --cpu-list "$wine_cpu" env -u TMPDIR \
  PATH="$repo_root/scripts:$PATH" \
  WINEARCH=win32 \
  WINEPREFIX="$wine_prefix" \
  WINEDEBUG="${TH123_WINEDEBUG:--all}" \
  DISPLAY= WAYLAND_DISPLAY= \
  WINEDLLOVERRIDES='winemenubuilder.exe=d;mscoree,mshtml=d' \
  "$@"
