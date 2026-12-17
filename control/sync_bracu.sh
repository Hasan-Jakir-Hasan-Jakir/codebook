#!/usr/bin/env bash
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"
cd "$ROOT_DIR"

mkdir -p codes

find ../BRACU/content -type f -name "*.h" | while read -r src; do
    base=$(basename "$src" .h)
    dest="codes/${base}.cpp"
    sed '/^#pragma once/d' "$src" > "$dest"
    echo "Synced: $dest"
done