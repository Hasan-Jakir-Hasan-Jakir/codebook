#let team_name = "MBSTU_Loss_Project"

// Standard CP monospace fonts matching the reference image
#let mono_fonts = (
  "Consolas",
  "Courier New",
  "Liberation Mono",
  "DejaVu Sans Mono",
)

// Standard KACTL serif font for headers/titles
#let serif_fonts = ("Linux Libertine", "Times New Roman", "Serif")

// Page geometry for dense 3-column A4 Landscape (297mm x 210mm)
#let margin_x = 8mm
#let margin_top = 12mm
#let margin_bottom = 8mm
#let col_gutter = 4mm 
#let col_width = (297mm - 2 * margin_x - 2 * col_gutter) / 3 

// 1. Landscape A4, 3 columns, faint vertical column dividers
#set page(
  paper: "a4",
  flipped: true,
  columns: 3,
  margin: (top: margin_top, bottom: margin_bottom, x: margin_x),
  header-ascent: 4mm,
  header: context {
    set text(font: serif_fonts, size: 9pt, fill: black)
    let page_num = counter(page).display("1")
    
    // Dynamically fetch all algorithm names appearing on the current page
    let headings = query(heading.where(level: 1))
      .filter(h => h.location().page() == here().page())
      .map(h => h.body)
      
    let center_text = if headings.len() > 0 {
      headings.join("  ")
    } else {
      []
    }
    
    stack(
      spacing: 1.5mm,
      grid(
        columns: (1fr, 2fr, 1fr),
        align: (left, center, right),
        text(weight: "bold", team_name),
        text(weight: "bold", center_text),
        text(weight: "bold", page_num),
      ),
      line(length: 100%, stroke: 0.5pt + luma(100)),
    )
  },
  background: {
    let line_h = 210mm - margin_top - margin_bottom
    let x1 = margin_x + col_width + col_gutter / 2
    let x2 = margin_x + 2 * col_width + 3 * col_gutter / 2
    
    place(
      top + left,
      dx: x1,
      dy: margin_top,
      line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(200)),
    )
    place(
      top + left,
      dx: x2,
      dy: margin_top,
      line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(200)),
    )
  },
)

#set columns(gutter: col_gutter)

// 2. Base text & paragraph density 
#set text(
  font: serif_fonts,
  size: 8pt,
  fill: black,
)
#show raw: set text(
  font: mono_fonts,
  size: 7.5pt,
  weight: "regular", // KACTL code is standard weight
  ligatures: false,
)
// GAP INCREASED HERE: 0.55em provides better readability over 0.35em
#set par(leading: 0.55em, justify: false) 

// 3. KACTL-style Headings (Filename left, line count right, green stroke)
#set heading(numbering: none)
#show heading.where(level: 1): it => block(
  width: 100%,
  stroke: (bottom: 0.5pt + rgb("007a33")), // Greenish underline
  inset: (bottom: 2pt),
  above: 8pt,
  below: 4pt,
  grid(
    columns: (1fr, auto),
    align: (left, bottom + right),
    text(font: serif_fonts, fill: black, weight: "bold", size: 9.5pt, it.body),
    // Typst can't natively hash files yet, so we mock the hash/line count visual
    text(font: mono_fonts, fill: rgb("007a33"), size: 6pt, "d41d8c, auto lines") 
  )
)

// 4. Pure white code blocks (Zebra striping removed, line wrap enabled)
#show raw.where(block: true): it => block(
  width: 100%,
  above: 2pt,
  below: 2pt,
  {
    // LINE WRAP FIX: Injects a zero-width space to force Typst to wrap long overflowing lines
    show regex("\S"): i => sym.zws + i
    it
  }
)

// 5. Read order.txt (No title mangling, preserve .h/.cpp extensions)
#let make_title(filename) = {
  filename.split("/").last()
}

#let entries = (
  read("order.txt")
    .split("\n")
    .map(line => line.trim())
    .filter(line => line != "" and not line.starts-with("//") and not line.starts-with("#"))
    .map(line => {
      let parts = line.split(regex("[\\s,]+")).filter(p => p != "")
      let file = parts.first()
      let deps = parts.slice(1)
      let target = if file.contains(".") { file } else { file + ".cpp" }
      (file: file, target: target, clean_title: make_title(target), deps: deps)
    })
)

// 6. Compact 2-Column Table of Contents
// TITLE BANNER REMOVED
#context {
  set text(font: serif_fonts, size: 8pt, weight: "bold", fill: black)
  let headings = query(heading.where(level: 1))
  let items = ()
  for (i, entry) in entries.enumerate() {
    let page_num = if i < headings.len() {
      str(headings.at(i).location().page())
    } else {
      "?"
    }
    let line_item = box(
      width: 100%,
      [#entry.clean_title #box(width: 1fr, repeat[.]) #page_num],
    )
    if i < headings.len() {
      items.push(link(headings.at(i).location(), line_item))
    } else {
      items.push(line_item)
    }
  }
  let half = calc.ceil(items.len() / 2)
  let left_items = items.slice(0, half)
  let right_items = items.slice(half)
  table(
    columns: (1fr, 1fr),
    stroke: none,
    inset: (x: 2pt, y: 3pt),
    table.vline(x: 1, start: 0, stroke: 0.5pt + black),
    stack(dir: ttb, spacing: 0.44em, ..left_items),
    stack(dir: ttb, spacing: 0.44em, ..right_items),
  )
}

// 7. Auto-generate code sections
#for entry in entries {
  let title = if entry.deps.len() > 0 {
    [#entry.clean_title \[#entry.deps.join(", ")\]]
  } else {
    [#entry.clean_title]
  }
  heading(level: 1, title)
  raw(read("codes/" + entry.target).trim(at: end), lang: "cpp", block: true)
}