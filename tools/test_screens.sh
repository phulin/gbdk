#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "$0")/.." && pwd)"
rom_path="$repo_root/src/LanternDepths.gb"
baseline="$repo_root/tests/baselines/boot.png"
candidate="$repo_root/artifacts/screens/boot_candidate.png"
diff="$repo_root/artifacts/screens/boot_diff.png"

if [[ ! -f "$rom_path" ]]; then
  echo "ROM not found at $rom_path. Build it first." >&2
  exit 1
fi

mkdir -p "$(dirname "$baseline")" "$(dirname "$candidate")"

source "$repo_root/.venv/bin/activate"

if [[ ! -f "$baseline" ]]; then
  echo "Baseline missing; capturing initial baseline at $baseline"
  python3 "$repo_root/.agents/skills/pyboy-run/pyboy_run.py" "$rom_path" \
    --ticks 180 \
    --screenshot "$baseline"
  exit 0
fi

python3 "$repo_root/.agents/skills/pyboy-screenshot-regression/compare_screenshot.py" "$rom_path" \
  --baseline "$baseline" \
  --ticks 180 \
  --candidate "$candidate" \
  --diff "$diff"
