# Architecture: Typst Engine & Styling System

This document explains how the PDF is assembled from source files by [`control/main.typ`](../control/main.typ), [`control/page.typ`](../control/page.typ), [`control/layout.typ`](../control/layout.typ), and [`styles/*.typ`](../styles/).

---

## 1. Execution Flow (`control/main.typ`)

1. **Metadata & Cover Page**:
   - Defines `team_name`, `university`, `members`, `logo_path`, and `order_file` (`"order.txt"`).
   - Sets PDF document metadata (`#set document(...)`) and calls `cover.render(...)` from [`control/page.typ`](../control/page.typ) to emit an unnumbered, headerless A4 cover page.
2. **Dynamic Folder Discovery**:
   - Calls `layout.discover_folders(order_file, load_folder_style)`.
   - Scans every non-comment line in `order.txt`, extracts the top-level folder prefix (e.g. `codes`, `contest`, `maths`, `documents`), and imports `../styles/<folder>.typ` expecting a `style` dictionary.
   - *Invariant*: Referencing a folder without a corresponding `styles/<folder>.typ` fails compilation immediately.
3. **Global Page Setup**:
   - Applies `#show: layout.apply.with(team_name: team_name, reset_page_num: true)`.
   - Resets the page counter to `1` after the cover page.
4. **Parsing & Per-Folder Preparation**:
   - `layout.parse_entries(order_file, folders)` reads each file from disk, computes line counts, assigns 2-digit sequential IDs (`01`, `02`, …), and resolves dependency names to entry IDs.
   - `layout.prepare_folders(entries, folders)` invokes each folder style's optional `prepare(folder_entries, all_entries, deps_by_id)` hook (used by `styles/codes.typ` for type extraction).
5. **Deferred Packing & Rendering**:
   - `layout.render_toc(...)` and `layout.render_sections(...)` emit Typst `metadata` packets (`_trd_kind: "toc"` and `_trd_kind: "sections"`).
   - `layout.apply` intercepts those packets via `collect_packets(body)` and feeds them into `pack_and_render(packets)`.

---

## 2. Page Geometry & Custom 3-Column Packer (`control/layout.typ`)

### Geometry Constants
- **Paper**: Portrait A4 (`210mm × 297mm`)
- **Columns**: `num_cols = 3`
- **Margins**: `margin_x = 4.5mm`, `margin_top = 22.0mm` (clears a top-left diagonal staple + running header bar), `margin_bottom = 4.5mm`
- **Column gutter**: `col_gutter = 2.4mm`
- **Computed column width**: `(210mm - 2*4.5mm - 2*2.4mm) / 3 ≈ 65.4mm`
- **Computed column height**: `297mm - 22.0mm - 4.5mm = 270.5mm` (minus `col_safety = 0.5pt` to prevent sub-pixel overflow)
- **Header & Background**: Full-width bold sans-serif header (`team_name` left, page number right, bottom border `0.45pt + luma(130)`), plus two static vertical divider lines placed in the page background at the gutter midpoints.

### Why a Custom Packer?
Instead of Typst's built-in multi-column layout, `pack_and_render` packs content explicitly into column arrays and renders each page as a 3-column `grid`:

- **Atoms**: Each style implements `build_atoms(entry, state, doc)` returning a list of atoms:
  - `kind: "block"`: Atomic content with `body`, optional `measure_body`, `above`/`below` spacing, and `sticky` flag.
  - `kind: "raw"`: Splittable source-code block with `content`, `lines`, `lang`, `theme`, `fonts`, `code_size`, `leading`, `tab_size`, and `post_process`.
- **Sticky Headings**: Before placing a `sticky: true` atom (e.g., a section pill or subheading), `min_group_height` measures the heading plus any chained sticky headers and the first body line/block. If the group won't fit in the remaining column height, the entire group moves to the next column — preventing orphaned headings.
- **Line-Level Code Splitting (`kind: "raw"`)**:
  1. Drops leading blank lines at the top of a new column after a mid-file wrap.
  2. Fast-path checks if all remaining lines fit in the current column.
  3. Otherwise binary-searches the largest fitting slice `[line_idx, best)` using fast unhighlighted rendering, then refines `best` up/down against exact syntax-highlighted rendering (`highlight: true`) so no vertical space is wasted and no column overflows.
- **Hyperlinked 2-Column TOC**: `build_toc_atoms` queries `heading.where(level: 1)` for page numbers (using `"00"` on pass 1 for stable 2-pass convergence), links each entry to its heading, and binary-searches chunk sizes if the TOC exceeds one column height.

---

## 3. Dependency Resolution (`parse_entries`)

Each non-comment line in `order.txt` has the format:
```text
<folder>/<rel_path>  [dep1, dep2, ...]
```
- Commas and whitespace both separate dependencies.
- If the filename has no extension and the folder's style defines `default_ext`, it is appended automatically.
- Dependency names are resolved in priority order:
  1. Explicit `folder/path` (with or without extension)
  2. Same-folder match (`entry_folder:dep`, with or without `default_ext`)
  3. Global bare filename / stem match (first-seen wins)
  4. Numeric ID (`1`, `01`) or literal fallback if unresolved.

---

## 4. Per-Folder Style Contract (`styles/*.typ`)

Every `styles/<folder>.typ` exports `#let style = (...)` with:
- `name`: folder name string
- `default_ext`: optional default extension (e.g. `".cpp"`, `".txt"`, `".sh"`)
- `colors`: dictionary (must include `toc_fg` if custom TOC color is desired)
- `toc_title(entry)`: formats the label shown in the Table of Contents
- `prepare(folder_entries, all_entries, deps_by_id)`: optional pre-pass returning folder `state` (or `none`)
- `render_heading(entry, heading_body, doc)`: renders the black KACTL-style title bar with line count
- `render(entry, state, doc)` & `build_atoms(entry, state, doc)`: renders section content (the packer prefers `build_atoms` when present)

### Implemented Styles

| Style File | Folder | Font & Target Width | Special Behavior |
| :--- | :--- | :--- | :--- |
| [`styles/codes.typ`](../styles/codes.typ) | `codes/` | `Iosevka Fixed`, 63 chars, max `6.3pt`, `tab_size: 2` | Print-light TextMate theme (`TRD Print Light`) + static regex type extractor across `template.cpp`, transitive deps, and template params to color types blue (`#1D4ED8`) without clobbering comments/literals/keywords. |
| [`styles/contest.typ`](../styles/contest.typ) | `contest/` | `Iosevka Fixed`, 63 chars, max `6.3pt`, `tab_size: 2` | Same print theme; auto-detects syntax highlighting from extension (`.sh`→`bash`, `.bat`→`bat`, `.h`/`.cpp`→`cpp`, `.tex`→`tex`, `.py`→`python`, else `txt`); keeps extensions visible in TOC. |
| [`styles/maths.typ`](../styles/maths.typ) | `maths/` | Serif + `Libertinus Math` / `STIX Two Math`, 48-char scale | Evaluates `$...$` via Typst `eval(..., mode: "markup")` with `mod`, `lcm`, `mex`, `ord` ops; scales equation size by `1 / 0.70` so subscripts stay legible; styles `=== ... ===` subheaders and `Key:` labels. |
| [`styles/documents.typ`](../styles/documents.typ) | `documents/` | Serif + mono fallback, 48-char scale | Renders `=== ... ===` subheaders, `! ` red warning boxes, `[ ] ` checkboxes, `Key:` mini-headers / hanging bullets, and purple-bordered grey code/command blocks. |

### Adding a New Content Folder
1. Create `<new_folder>/` at the workspace root.
2. Add `styles/<new_folder>.typ` exporting `#let style = (...)` (use `styles/contest.typ` or `styles/documents.typ` as a template).
3. Reference `<new_folder>/<file>` in `control/order.txt` and recompile.
