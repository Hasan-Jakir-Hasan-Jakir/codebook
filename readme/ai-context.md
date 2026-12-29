# TRD Workspace — Portable Context Brief (AI / Onboarding)

> **Self-contained summary** designed to be passed around as a single file or pasted into an AI context window so any human or agent immediately understands how this workspace operates.

---

## 1. What This Repo Is
A **Typst-based ICPC Team Reference Document (TRD) / Codebook** for team **MBSTU_Vangachora** (*Mawlana Bhashani Science and Technology University*; members: Mahmud Un Naby Saikat, Hasan Jakir, Md Asaduzzaman).
It compiles C++ templates, contest scripts, math sheets, and CP playbooks into a dense **A4 Portrait, 3-column PDF** (`control/main.pdf`).

## 2. Build & Common Commands
- **Compile PDF**: `typst compile --root . control/main.typ control/main.pdf`.
- **Format C++ + Compile**: `./control/format_all.sh` (runs `~/.vscode/extensions/local.trd-cpp-formatter-1.0.2/formatter.js` then compiles `control/main.pdf`).
- **Strip KACTL header metadata** (`Author`/`Date`/`Source`/`License` in `codes/*.cpp`): `python3 control/clean_headers.py`.
- **Run overnight verification**: `python3 scripts/overnight_verify.py` (resumable via `verification_progress.jsonl`).

## 3. Architecture & File Map
- `control/main.typ`: Entry point. Stores team metadata, renders cover page (`control/page.typ` + `/assets/Logo_Of_MBSTU.png`), loads `styles/<folder>.typ` dynamically for each folder in `control/order.txt`, applies `control/layout.typ`, renders TOC + sections.
- `control/layout.typ` (657 lines): Core engine:
  - A4 portrait, 3 equal-height columns, `22.0mm` top margin (top-left diagonal staple + header bar), `4.5mm` side/bottom margins, `2.4mm` gutters with vertical dividers, running header (team name + page number reset to `1` after cover).
  - **Custom 3-column atom packer (`pack_and_render`)**: Consumes `block` and `raw` atoms from `build_atoms`. Keeps `sticky` headings attached to their first body line; splits `raw` code blocks line-by-line via binary search (unhighlighted estimate + highlighted refinement); splits 2-column hyperlinked TOC across columns if needed.
  - **Entry parser (`parse_entries`)**: Reads `control/order.txt` lines `<folder>/<file> [dep1, dep2, ...]`, assigns 2-digit IDs (`01`, `02`, …), appends folder `default_ext`, counts lines, resolves deps to entry IDs shown in headings (`ID. file [deps]`).
- `control/order.txt` vs `control/_order.txt`: `order.txt` is the active curated list (~60 entries); `_order.txt` is an expanded full catalog (~140+ entries).
- `styles/<folder>.typ`: Required style module for every folder in `order.txt`:
  - `styles/codes.typ`: `.cpp`, `Iosevka Fixed`, **63 chars/col**, max `6.3pt`, `tab_size: 2`, `TRD Print Light` TextMate theme + regex type-extractor across `template.cpp` & transitive deps (colors types `#1D4ED8`).
  - `styles/contest.typ`: `.sh` default, same 63-char print theme, auto-detects lang by extension, preserves extensions in TOC.
  - `styles/maths.typ`: `.txt`, 48-char scale, `=== Section ===` subheaders, `//` or `# ` notes, `Key:` blue labels, Typst `$...$` math via `eval(..., mode: "markup")` with `mod`/`lcm`/`mex`/`ord`.
  - `styles/documents.typ`: `.txt`, 48-char scale, `=== Section ===` subheaders, `! ` red warning boxes, `[ ] ` checkboxes, `Key:` mini-headers/bullets, auto-detected purple-bordered code/command blocks.
- Content folders:
  - `codes/`: ~177+ C++ templates (`.cpp`), anchored by `codes/template.cpp`.
  - `contest/`: `setup.txt`, `stress.sh`, `troubleshoot.txt`.
  - `maths/`: `.txt` formula sheets (`constants`, `OEISTables`, `numberTheory`, `combinatorics`, `geo2D3D`, `calculusSeries`).
  - `documents/`: `.txt` playbooks (`flowGraphReductions`, `gameTheory`, `CPFacts`).
- Verification pipeline:
  - `.agents/agents/icpc-verifier.md`: Subagent spec (compiles C++ with `-std=c++20 -O2 -Wall -Wextra -fsanitize=address,undefined`, ≥1,000 randomized + edge-case brute-force tests, or Python/`sympy` math checks, in `/tmp/icpc_test/<name>`).
  - `scripts/verify_codebook.py`: Parallel workflow runner (up to 5 workers).
  - `scripts/overnight_verify.py`: Sequential `agy` CLI runner with 15-min quota backoff.
  - `VERIFICATION_REPORT.md` & `verification_progress.jsonl`: Latest completed run audited **197 files** (`177 PASS`, `20 FIXED`, `0 NEEDS_HUMAN_REVIEW`).

## 4. Key Invariants & Gotchas
1. **Must compile from repo root**: `typst compile --root . control/main.typ control/main.pdf` (paths like `/assets/Logo_Of_MBSTU.png` and `../<folder>/<file>` depend on `--root .`).
2. **63-char rule for code**: `.vscode/settings.json` (`wordWrapColumn: 63`, `tabSize: 2`, `fontLigatures: false`) and `styles/codes.typ` (`target_chars = 63`) must stay in sync.
3. **Folder ↔ Style 1:1 mapping**: Every folder prefix in `order.txt` must have `styles/<folder>.typ`.
