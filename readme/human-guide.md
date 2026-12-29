# Human-Friendly Guide to the TRD Codebook

Welcome! This is the **ICPC Team Reference Document (TRD)** for **MBSTU_Vangachora**. In plain terms, it takes your C++ templates, math formulas, contest tips, and setup scripts and packs them into a clean, compact, 3-column A4 PDF (`control/main.pdf`) ready to print and bring to a contest.

You don't need to understand Typst internals to use or edit this repo. Everything you'll normally do is covered below.

---

## What Each Folder Is For

- **`codes/`** — All your C++ algorithm templates (`.cpp`).
- **`maths/`** — Formula sheets (`.txt`), like number theory, combinatorics, geometry, and constants.
- **`documents/`** — Playbooks and cheat sheets (`.txt`), like game theory, flow reductions, and CP facts.
- **`contest/`** — Contest-day helpers (`setup.txt`, `stress.sh`, `troubleshoot.txt`).
- **`control/`** — The "control room": decides **which** files go into the PDF (`order.txt`), sets the cover page & team info (`main.typ`, `page.typ`), and holds the finished PDF (`main.pdf`).
- **`styles/`** — Controls how each folder looks in the PDF (fonts, colors, headings). You rarely need to touch this.
- **`assets/`** — Images (currently just the MBSTU logo for the cover page).

---

## Everyday Tasks ("How Do I…?")

### 1. Build the PDF
Open a terminal in the main `TRD/` folder and run:
```bash
typst compile --root . control/main.typ control/main.pdf
```
Your updated PDF will be saved to **`control/main.pdf`**.

If you want to auto-format all C++ files and build the PDF in one step:
```bash
./control/format_all.sh
```

> **Tip:** Always run the compile command from the main `TRD/` folder (not from inside `control/`), because `--root .` tells Typst where to find `codes/`, `maths/`, and `assets/`.

---

### 2. Choose Which Files Go Into the PDF
Open **[`control/order.txt`](../control/order.txt)**.

- Every file listed there gets printed in the PDF, **in that exact order**.
- Lines starting with `#` are just comments (ignored by the compiler).
- You can add a `#` at the start of a line to temporarily hide a file without deleting it.
- Anything written *after* a filename is its list of dependencies (used to show cross-reference numbers in the heading and color shared types in blue):
  ```text
  codes/LCA.cpp                   template, RMQ
  codes/PointInsideHull.cpp       template, Point, sideOf, OnSegment
  ```

**What is `control/_order.txt`?**
Think of `_order.txt` as your **master warehouse** (around 140+ templates), and `order.txt` as your **contest backpack** (the ~60 essential ones you actually print). Copy lines from `_order.txt` into `order.txt` whenever you want to bring an extra topic.

---

### 3. Change the Team Name, Members, or Logo
Open **[`control/main.typ`](../control/main.typ)** and edit lines 5–9:
```typst
#let team_name = "MBSTU_Vangachora"
#let university = "Mawlana Bhashani Science and Technology University"
#let members = ("Mahmud Un Naby Saikat", "Hasan Jakir", "Md Asaduzzaman")
#let logo_path = "/assets/Logo_Of_MBSTU.png"
#let order_file = "order.txt"
```
That automatically updates both the cover page and the running header at the top of every page.

---

### 4. Add a New C++ Template
1. Put your `.cpp` file inside `codes/` (for example, `codes/MyAlgo.cpp`).
2. Keep lines **63 characters or shorter** so nothing wraps awkwardly in the 3-column layout (VS Code already shows a vertical ruler at column 63).
3. Use **2-space indentation**.
4. Add a line for it in `control/order.txt`:
   ```text
   codes/MyAlgo.cpp                template
   ```
5. Recompile the PDF.

**Nice bonus:** You don't have to manually color your custom `struct` or `using` types — the builder automatically detects them (including anything from `template.cpp` and listed dependencies) and highlights them in blue.

---

### 5. Write or Edit Math Sheets (`maths/*.txt`)
You just write plain text with a tiny bit of simple markup:

```text
=== Modular Arithmetic ===
// This shows up as a small grey note

Fermat: $a^(p-1) equiv 1 (mod p)$
Wilson: $(p-1)! equiv -1 (mod p)$

$sum_(i=1)^n i = (n(n+1)) / 2$
```
- `=== Title ===` makes a grey section banner.
- `Label: ...` turns `Label:` bold blue.
- Anything inside `$ ... $` is rendered as real math (Typst math syntax, with `mod`, `lcm`, `mex`, and `ord` ready to use).
- Leave a blank line to add a bit of breathing room between groups of formulas.

---

### 6. Write or Edit Notes & Playbooks (`documents/*.txt`)
Also plain text, with easy visual callouts:

```text
=== Before Submitting ===
! Always check for 64-bit integer overflow!
[ ] Tested N = 0 and N = 1
[ ] Cleared global arrays between test cases

Time Limit:
Check for accidental O(N^2) loops or copying vectors by value.

$ g++ -O2 -Wall sol.cpp -o sol
```
- `=== Title ===` → grey section banner.
- `! text` → red warning box.
- `[ ] text` → checkbox item.
- `Heading:` (alone on a line) → underlined mini-header.
- `Key: text` → bold teal label + bullet.
- Lines starting with `$ ` (or code/flags like `#pragma`, `-D`, `{`) → shaded command/code box.

---

## Quick Troubleshooting

- **"My new file isn't showing up in the PDF."**
  Make sure you added it to `control/order.txt` (not just `control/_order.txt`) and recompiled.
- **"Typst says file not found or path error."**
  Make sure you ran `typst compile --root . control/main.typ control/main.pdf` from the root `TRD/` directory, and that every entry in `order.txt` includes its folder prefix (like `codes/Foo.cpp`, not just `Foo.cpp`).
- **"A line of code is wrapping weirdly in the PDF."**
  The column fits **63 characters** per line. Shorten or split any line longer than 63 characters (check the vertical ruler in VS Code).
- **"I want to add a brand-new folder (e.g., `tricks/`)."**
  Every folder used in `order.txt` needs a matching style file in `styles/` (e.g., `styles/tricks.typ`). Copy `styles/documents.typ` or `styles/contest.typ` as a starting point.

---

## Need Deeper Details?
- Want to understand how the 3-column packing engine or syntax highlighting works? See [`architecture.md`](./architecture.md).
- Want a compact single-file summary to paste into an AI assistant? See [`ai-context.md`](./ai-context.md).
