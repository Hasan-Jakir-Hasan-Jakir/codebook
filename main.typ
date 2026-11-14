#let team_name = "MBSTU_Loss_Project"

#let mono_fonts = (
  "Source Code Pro",
  "Adwaita Mono",
  "Liberation Mono",
  "DejaVu Sans Mono",
)

// Page geometry constants for A4 Landscape (297mm x 210mm)
#let margin_x = 5mm
#let margin_top = 7.5mm
#let margin_bottom = 5mm
#let col_gutter = 3mm // 1.5mm white space + 0.5pt line + 1.5mm white space
#let col_width = (297mm - 2 * margin_x - 2 * col_gutter) / 3 // 93.67mm per column

// 1. Landscape A4, 3 columns, thin vertical column dividers
#set page(
  paper: "a4",
  flipped: true,
  columns: 3,
  margin: (top: margin_top, bottom: margin_bottom, x: margin_x),
  header-ascent: 1.2mm,
  header: context {
    set text(font: mono_fonts, size: 7.5pt, weight: "bold", fill: black)
    stack(
      spacing: 0.8mm,
      grid(
        columns: (1fr, auto),
        align: (left, right),
        [#team_name],
        [Page #counter(page).display("1 / 1", both: true)],
      ),
      line(length: 100%, stroke: 0.5pt + black),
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
      line(angle: 90deg, length: line_h, stroke: 0.5pt + black),
    )
    place(
      top + left,
      dx: x2,
      dy: margin_top,
      line(angle: 90deg, length: line_h, stroke: 0.5pt + black),
    )
  },
)

#set columns(gutter: col_gutter)

// 2. Base text & paragraph density (sized & weighted for 1m B&W legibility)
#set text(
  font: mono_fonts,
  size: 8.5pt,
  weight: "medium",
  fill: black,
  ligatures: false,
)
#show raw: set text(
  font: mono_fonts,
  size: 8.5pt,
  weight: "medium",
  fill: black,
  ligatures: false,
)
#set par(leading: 0.46em, spacing: 0.55em, justify: false)

// 3. High-contrast monochrome headings (pure black & white, no grey shades)
#set heading(numbering: "1.")
#show heading.where(level: 1): it => block(
  width: 100%,
  fill: black,
  inset: (x: 4pt, y: 3pt),
  above: 3pt,
  below: 3pt,
  radius: 1pt,
  text(font: mono_fonts, fill: white, weight: "bold", size: 9.5pt, it),
)
#show heading.where(level: 2): it => block(
  width: 100%,
  stroke: (bottom: 0.8pt + black),
  inset: (bottom: 2pt),
  above: 3pt,
  below: 2pt,
  text(font: mono_fonts, fill: black, weight: "bold", size: 8.5pt, it),
)

#let render_code_str(s) = {
  text(
    font: mono_fonts,
    size: 8.5pt,
    weight: "medium",
    fill: black,
    ligatures: false,
    s.replace(" ", "\u{00a0}"),
  )
}

// Helper to split a single line into wrapped segments that fit max_chars
#let wrap_line(s, max_chars) = {
  let clean = s.replace("\r", "").replace("\t", "    ")
  let chars = clean.clusters()
  if chars.len() <= max_chars {
    return (render_code_str(clean),)
  }
  let parts = ()
  let rem = chars
  let limit = max_chars
  let break_chars = (" ", ",", ";", "(", ")", "[", "]", "{", "}", "+", "-", "*", "/", "=", "<", ">", ":", "|", "&")
  while rem.len() > max_chars {
    // Find a clean break point near limit if available, otherwise break at limit
    let split_idx = limit
    let min_idx = calc.max(1, limit - 12)
    let idx = limit
    while idx >= min_idx {
      if break_chars.contains(rem.at(idx - 1)) {
        split_idx = idx
        break
      }
      idx -= 1
    }
    let chunk = rem.slice(0, split_idx).join("")
    parts.push(render_code_str(chunk))
    rem = rem.slice(split_idx)
  }
  if rem.len() > 0 {
    parts.push(render_code_str(rem.join("")))
  }
  parts
}

// 4. Pure B&W unambiguous code blocks without line numbers
#set raw(theme: none)
#show raw.where(block: true): it => context {
  let char_w = measure(render_code_str("M")).width
  let max_chars = calc.max(10, calc.floor(col_width / char_w))
  let visual_lines = ()
  for line in it.lines {
    for seg in wrap_line(line.text, max_chars) {
      visual_lines.push(seg)
    }
  }
  block(
    width: 100%,
    inset: (y: 1pt),
    stack(
      dir: ttb,
      spacing: 0.44em,
      ..visual_lines
    ),
  )
}

// 5. Read order.txt and helper to format topic titles
// Converts "segment_tree.cpp" -> "Segment Tree"
#let make_title(filename) = {
  let clean = filename.split("/").last()
  let base = if clean.ends-with(".cpp") {
    clean.slice(0, clean.len() - 4)
  } else if clean.ends-with(".cc") or clean.ends-with(".py") {
    clean.slice(0, clean.len() - 3)
  } else if clean.ends-with(".h") or clean.ends-with(".c") {
    clean.slice(0, clean.len() - 2)
  } else if clean.ends-with(".txt") {
    clean.slice(0, clean.len() - 4)
  } else {
    clean
  }
  base
    .replace("_", " ")
    .replace("-", " ")
    .split(" ")
    .filter(w => w != "")
    .map(w => upper(w.first()) + w.slice(1))
    .join(" ")
}

// Read filenames and prerequisite topic numbers in exact line order from order.txt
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

// 6. Compact 2-Column Table of Contents (column-major, dotted leaders, column divider)
#context {
  set text(font: mono_fonts, size: 7.5pt, weight: "bold", fill: black)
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
      [#(i + 1). #entry.clean_title #box(width: 1fr, repeat[.]) #page_num],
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
    inset: (x: 4pt, y: 3pt),
    table.header(
      table.cell(
        colspan: 2,
        fill: black,
        inset: (x: 4pt, y: 3pt),
        text(fill: white, weight: "bold", size: 8.5pt, [Contents]),
      ),
    ),
    table.vline(x: 1, start: 1, stroke: 0.5pt + black),
    stack(dir: ttb, spacing: 0.44em, ..left_items),
    stack(dir: ttb, spacing: 0.44em, ..right_items),
  )
}

// 7. Auto-generate code sections from order.txt
#for entry in entries {
  let title = if entry.deps.len() > 0 {
    [#entry.clean_title \[#entry.deps.join(", ")\]]
  } else {
    [#entry.clean_title]
  }
  heading(level: 1, title)
  raw(read("codes/" + entry.target).trim(at: end), lang: "cpp", block: true)
}
