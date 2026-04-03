#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "$0")/.." && pwd)"
rom_path="$repo_root/src/LanternDepths.gb"
route_path="$repo_root/tests/routes/boot_smoke.json"

if [[ ! -f "$rom_path" ]]; then
  echo "ROM not found at $rom_path. Build it first." >&2
  exit 1
fi

source "$repo_root/.venv/bin/activate"
cd "$repo_root"
python3 "$repo_root/.agents/skills/pyboy-smoke-route/run_route.py" "$rom_path" --route "$route_path"
