# Authoring & Formatting Guide

This guide covers how to add, edit, format, and organize content across all four content folders and `control/order.txt`.

---

## 1. Managing Included Files (`control/order.txt`)

[`control/order.txt`](../control/order.txt) controls the exact set and order of files compiled into `control/main.pdf`.

- **Blank lines** and lines starting with `#` or `//` are ignored (used as visual section comments like `# Data Structures`).
- **Entry syntax**:
  ```text
  codes/LCA.cpp                   template, RMQ
  codes/PointInsideHull.cpp       template, Point, sideOf, OnSegment
  maths/numberTheory.txt
  documents/gameTheory.txt
  ```
- Every entry **must** include its folder prefix (`codes/`, `contest/`, `maths/`, `documents/`).
- Dependencies after the file path are optional and can be separated by spaces and/or commas. Bare names (like `template` or `Point`) resolve within the same folder first.
- **Active vs. Full Catalog**:
  - [`control/order.txt`](../control/order.txt): Curated compact subset (~60 entries) for contest printing.
  - [`control/_order.txt`](../control/_order.txt): Full catalog (~140+ entries) kept as a reference/backup.

---

## 2. Authoring C++ Templates (`codes/*.cpp`)

- **Column width**: Keep lines **≤ 63 characters** (matches `target_chars = 63` in [`styles/codes.typ`](../styles/codes.typ) and `editor.wordWrapColumn: 63` in [`.vscode/settings.json`](../.vscode/settings.json)).
- **Indentation**: 2 spaces (`tab_size = 2`), no font ligatures.
- **Template dependencies**:
  - `codes/template.cpp` is automatically treated as a global type seed whenever its filename contains `template` (case-insensitive). If `template.cpp` is ever omitted from `order.txt`, add `"codes/template.cpp"` to `extra_type_files` in `styles/codes.typ`.
  - List any sibling template dependencies in `order.txt` so their types are highlighted in blue and their numeric IDs appear in the heading.
- **Type highlighting**: `styles/codes.typ` automatically colors:
  - Standard STL types (`vector`, `pair`, `set`, `map`, `bitset`, `mt19937`, `__int128`, etc.)
  - `struct` / `class` / `enum` / `union` names, `using Alias = ...`, `typedef ...`, `#define` type aliases, and template type parameters (`typename T` / `class T`).
  - Avoid naming variables/fields identically to custom or STL type names if you want clean color distinction.
- **Header comments**: Keep block headers compact; run `control/clean_headers.py` to strip `Author:`, `Date:`, `Source:`, and `License:` lines from leading `/* ... */` blocks.

---

## 3. Authoring Math Sheets (`maths/*.txt`)

Parsed line-by-line by [`styles/maths.typ`](../styles/maths.typ):

| Syntax | Rendered As |
| :--- | :--- |
| `=== Section Title ===` | Sticky grey full-width subheader banner |
| `// comment` or `# comment` | Muted grey monospace note |
| `Key: $formula$` (key ≤ 22 chars, no leading space, no `$` in key) | Bold blue `Key:` followed by evaluated Typst math |
| `Key: plain text` | Bold blue `Key:` followed by monospace text |
| Line containing `$` | Evaluated as Typst markup/math (`mod`, `lcm`, `mex`, `ord` pre-bound in scope) |
| Plain line (no `$`, no `Key:`) | Monospace text |
| Blank line | Larger vertical chunk gap (`5pt` vs `3pt` line gap) |

---

## 4. Authoring Playbooks & Checklists (`documents/*.txt`)

Parsed line-by-line by [`styles/documents.typ`](../styles/documents.typ):

| Syntax | Rendered As |
| :--- | :--- |
| `=== Section Title ===` | Sticky grey subheader banner |
| `! warning text` | Red-tinted callout box with red left border and bold `!` |
| `[ ] checklist item` | Hanging teal checkbox item |
| `Header:` (trailing colon, nothing after, ≤ 24 chars) | Sticky teal underlined mini-header |
| `Key: value` (≤ 24 chars, no leading space) | Teal bullet + bold teal key + serif body (or monospace if key contains `(`) |
| `// note` or `# note` | Muted grey italic note |
| Lines starting with `$ `, `{`, `}`, `[`, `]`, `"`, `#pragma`, `-D`, `-W`, `-f`, `./`, `__builtin_`, `__lg(`, or exact `done` | Grouped into a grey code/command block with a purple left border (`$ ` prompts highlighted purple) |
| Other non-empty lines | Hanging bullet item in serif prose |

---

## 5. Authoring Contest Utilities (`contest/*`)

Rendered verbatim by [`styles/contest.typ`](../styles/contest.typ) using the 63-char print theme:
- Syntax highlighting is chosen automatically from the file extension (`.sh`, `.bat`/`.cmd`, `.h`/`.hpp`/`.cpp`, `.tex`, `.py`, fallback `.txt`).
- File extensions are preserved in the TOC so pairs like `cf.sh` and `cf.bat` remain distinct.

---

## 6. Maintenance Scripts (`control/`)

| Script | What It Does |
| :--- | :--- |
| [`control/format_all.sh`](../control/format_all.sh) | Runs `~/.vscode/extensions/local.trd-cpp-formatter-1.0.2/formatter.js` from repo root, then compiles `control/main.typ` → `control/main.pdf`. |
| [`control/clean_headers.py`](../control/clean_headers.py) | Strips `Author:`, `Date:`, `Source:`, and `License:` lines from leading block comments in `codes/*.cpp` and compacts them to `/* ... */`. |
