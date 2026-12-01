#!/usr/bin/env bash
# Compile one C/C++ translation unit with pinned VC8 SP1 in isolated TH123 Wine prefix.
set -euo pipefail

repo_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
msvc_root=${TH123_MSVC8_ROOT:-$repo_root/.tools/msvc80-sp1}
wine_bin=${WINE:-wine}

if [[ $# -lt 2 ]]; then
  echo "usage: $0 SOURCE OUTPUT.obj [MSVC_FLAG...]" >&2
  exit 2
fi

source_path=$1
output_path=$2
shift 2

if [[ $# -eq 0 ]]; then
  flags=(/O2 /GS- /GR /EHsc /MT)
else
  flags=("$@")
fi

compiler="$msvc_root/bin/cl.exe"
if [[ ! -f "$source_path" ]]; then
  echo "missing source: $source_path" >&2
  exit 1
fi
if [[ ! -f "$compiler" ]]; then
  echo "missing pinned VC8 SP1 compiler; run scripts/bootstrap-local-tools.py" >&2
  exit 1
fi

expected_sha256=$(python3 - "$repo_root" <<'PY'
from pathlib import Path
import sys
import tomllib

with (Path(sys.argv[1]) / "config" / "tools.lock.toml").open("rb") as stream:
    print(tomllib.load(stream)["msvc8_sp1"]["components"]["compiler"]["sha256"])
PY
)
actual_sha256=$(sha256sum "$compiler" | awk '{print $1}')
if [[ "$actual_sha256" != "$expected_sha256" ]]; then
  echo "pinned VC8 SP1 compiler hash mismatch: $actual_sha256" >&2
  exit 1
fi

mkdir -p "$(dirname -- "$output_path")"

to_win() {
  local p
  p=$(realpath -m "$1")
  printf 'Z:%s\n' "${p//\//\\}"
}

source_win=$(to_win "$source_path")
output_win=$(to_win "$output_path")
src_include=$(to_win "$repo_root/src")
vc_bin_win=$(to_win "$msvc_root/bin")
vc_include=$(to_win "$msvc_root/include")
sdk_include=$(to_win "$msvc_root/PlatformSDK/Include")

extra_include_args=()
if [[ -n "${TH123_EXTRA_INCLUDE_DIRS:-}" ]]; then
  IFS=: read -r -a extra_dirs <<< "$TH123_EXTRA_INCLUDE_DIRS"
  for d in "${extra_dirs[@]}"; do
    inc_win=$(to_win "$d")
    extra_include_args+=("/I$inc_win")
  done
fi

WINEPATH="$vc_bin_win${WINEPATH:+;$WINEPATH}" \
INCLUDE="$src_include;$vc_include;$sdk_include" \
"$repo_root/scripts/run-headless-wine.sh" "$wine_bin" "$compiler" \
  /nologo /c "${flags[@]}" \
  "/I$src_include" "/I$vc_include" "/I$sdk_include" \
  "${extra_include_args[@]}" \
  "/Fo$output_win" "$source_win"
