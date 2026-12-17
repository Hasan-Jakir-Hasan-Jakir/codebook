#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "$SCRIPT_DIR")"

(cd "$ROOT_DIR" && node "$HOME/.vscode/extensions/local.trd-cpp-formatter-1.0.2/formatter.js")
typst compile --root "$ROOT_DIR" "$SCRIPT_DIR/main.typ"
echo "Done -> $SCRIPT_DIR/main.pdf"

#run in terminal: ./format_all.sh