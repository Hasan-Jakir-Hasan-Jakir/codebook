# TRD — ICPC Team Reference Document (Codebook)

A **Typst-based ICPC Team Reference Document (TRD)** generator for team **MBSTU_Vangachora** (*Mawlana Bhashani Science and Technology University*). It compiles curated C++ templates, contest-day scripts, math reference sheets, and CP playbooks into a print-ready **portrait A4, 3-column PDF** with a cover page, hyperlinked Table of Contents, and custom print syntax/type highlighting.

> **Where to start?**
> - **Human / Teammate**: Start with [`human-guide.md`](./human-guide.md) for a plain-English, task-by-task walkthrough.
> - **AI / Single-File Handoff**: Use [`ai-context.md`](./ai-context.md) for a compact, self-contained brief you can paste into any prompt.

---

## Documentation Index

| File | Purpose |
| :--- | :--- |
| [`human-guide.md`](./human-guide.md) | Plain-English guide for teammates: everyday "How do I…?" tasks, copy-paste examples, and troubleshooting. |
| [`README.md`](./README.md) | Project overview, directory map, quick-start commands, and high-level pipeline. |
| [`ai-context.md`](./ai-context.md) | Compact, standalone single-file brief containing the full mental model, invariants, and file paths. |
| [`architecture.md`](./architecture.md) | Deep dive into `main.typ`, `page.typ`, `layout.typ` (3-column atom packer), and `styles/*.typ`. |
| [`authoring-guide.md`](./authoring-guide.md) | Detailed syntax reference for `order.txt`, C++ / maths / documents / contest entries, and `format_all.sh`. |
| [`verification.md`](./verification.md) | `icpc-verifier` subagent spec, past audit summary, and `contest/` utilities. |

---

## Quick Start

### Compile the PDF
Run from the repository root (`TRD/`):
```bash
typst compile --root . control/main.typ control/main.pdf
```

### Format C++ & Compile
```bash
./control/format_all.sh
```
Runs the local VS Code C++ formatter extension (`~/.vscode/extensions/local.trd-cpp-formatter-1.0.2/formatter.js`) across the workspace and then compiles `control/main.pdf`.

### Customize Team Metadata or Included Files
- **Team name, university, members, logo, or active order file**: edit the top variables in [`control/main.typ`](../control/main.typ).
- **Which files appear in the PDF (and in what order)**: edit [`control/order.txt`](../control/order.txt). An expanded full catalog is kept in [`control/_order.txt`](../control/_order.txt).

---

## High-Level Build Pipeline

```mermaid
flowchart LR
    Order["control/order.txt<br/>(paths + deps)"] --> Main["control/main.typ"]
    Cover["control/page.typ<br/>+ assets/Logo_Of_MBSTU.png"] --> Main
    Styles["styles/&lt;folder&gt;.typ<br/>(codes, contest, maths, documents)"] --> Main
    Content["Content Folders<br/>codes/, contest/, maths/, documents/"] --> Layout["control/layout.typ<br/>(parse, prepare, 3-col packer)"]
    Main --> Layout
    Layout --> PDF["control/main.pdf<br/>(A4 Portrait, 3 Columns)"]
```

---

## Workspace Directory Map

| Path | Role |
| :--- | :--- |
| `control/` | Typst entry point (`main.typ`), cover page (`page.typ`), 3-column layout engine (`layout.typ`), active & full inclusion lists (`order.txt`, `_order.txt`), compiled PDF (`main.pdf`), and formatting/build script (`format_all.sh`). |
| `styles/` | Pluggable per-folder Typst renderers (`codes.typ`, `contest.typ`, `maths.typ`, `documents.typ`). Every folder referenced in `order.txt` must have a matching file here. |
| `codes/` | ~177+ C++ competitive programming templates (`.cpp`), anchored by `codes/template.cpp`, formatted for 63-character columns. |
| `contest/` | Contest-day utilities included in the PDF: VS Code & bash setup (`setup.txt`), stress-test loop (`stress.sh`), and debugging checklist (`troubleshoot.txt`). |
| `maths/` | Plain-text (`.txt`) math formula sheets using `=== Section ===` headings and inline/block Typst `$...$` math. |
| `documents/` | Plain-text (`.txt`) CP playbooks and checklists using `=== Section ===`, `! ` warnings, `[ ] ` checkboxes, and `Key: value` items. |
| `assets/` | Static visual assets (`Logo_Of_MBSTU.png` for the cover page). |
| `.agents/` | Custom subagent definition (`agents/icpc-verifier.md`) for compiling and stress-testing individual codebook files. |
| `.vscode/` | Editor settings (`settings.json`) enforcing 63-column wrap/ruler, 2-space tabs, no ligatures, and Tinymist PDF export. |

---

## Key Conventions at a Glance
- **Page format**: Portrait A4, 3 equal-height columns, `22mm` top margin (clears a top-left diagonal staple + header bar), `4.5mm` side/bottom margins.
- **Line width**: `63` characters/line for `codes/` and `contest/` (using `Iosevka Fixed` monospace, max `6.3pt`, `tab_size = 2`); `48` characters/line target for `maths/` and `documents/`.
- **Dependencies**: Listed inline after each entry in `order.txt` (e.g., `codes/LCA.cpp template, RMQ`) and rendered as numeric entry IDs in headings (`14. LCA.cpp [04, 09]`).
- **Verification**: All 197 topic files passed an automated compilation/stress-test & math verification audit (177 `PASS`, 20 `FIXED`, 0 `NEEDS_HUMAN_REVIEW`).
