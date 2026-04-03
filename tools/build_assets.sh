#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "$0")/.." && pwd)"
generated_dir="$repo_root/src/assets/generated"

mkdir -p "$generated_dir/tiles" \
         "$generated_dir/sprites" \
         "$generated_dir/maps" \
         "$generated_dir/ui" \
         "$generated_dir/audio"

if ! find "$repo_root/assets" -type f -name '*.png' >/dev/null 2>&1; then
  echo "No source PNG assets found under $repo_root/assets; generated directories are ready."
  exit 0
fi

echo "Asset source discovery is wired up, but no concrete conversions are defined yet."
echo "Add png2asset commands to $0 as authored assets land."
