#let team_name = "MBSTU_Loss_Project"
#let target_chars = 48 // Must match VS Code's editor.wordWrapColumn

// Standard CP monospace fonts matching the reference image
#let mono_fonts = (
  "Consolas",
  "Courier New",
  "Liberation Mono",
  "DejaVu Sans Mono",
)

// Standard KACTL serif font for headers/titles
#let serif_fonts = ("Linux Libertine", "Times New Roman", "Serif")

// Page geometry for dense 4-column A4 Landscape (297mm x 210mm)
#let margin_x = 4.5mm
#let margin_top = 9.8mm
#let margin_bottom = 4.5mm
#let col_gutter = 2.4mm
#let col_width = (297mm - 2 * margin_x - 3 * col_gutter) / 4

// 1. Landscape A4, 4 columns, crisp vertical column dividers
#set page(
  paper: "a4",
  flipped: true,
  columns: 4,
  margin: (top: margin_top, bottom: margin_bottom, x: margin_x),
  header-ascent: 1.2mm,
  header: context {
    set text(font: serif_fonts, size: 8pt, fill: white)
    let page_num = counter(page).display("1")

    stack(
      spacing: 1pt,
      block(
        width: 100%,
        fill: black,
        inset: (x: 3pt, y: 1.5pt),
        grid(
          columns: (1fr, auto),
          align: (left + horizon, right + horizon),
          text(weight: "bold", team_name),
          text(weight: "bold", page_num),
        ),
      ),
      line(length: 100%, stroke: 0.5pt + black),
    )
  },
  background: {
    let line_h = 210mm - margin_top - margin_bottom
    let x1 = margin_x + col_width + col_gutter / 2
    let x2 = margin_x + 2 * col_width + 3 * col_gutter / 2
    let x3 = margin_x + 3 * col_width + 5 * col_gutter / 2

    place(
      top + left,
      dx: x1,
      dy: margin_top,
      line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(150)),
    )
    place(
      top + left,
      dx: x2,
      dy: margin_top,
      line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(150)),
    )
    place(
      top + left,
      dx: x3,
      dy: margin_top,
      line(angle: 90deg, length: line_h, stroke: 0.5pt + luma(150)),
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
#set raw(tab-size: 2) // Match VS Code's editor.tabSize: 2
#show raw: set text(
  font: mono_fonts,
  weight: "regular", // KACTL code is standard weight
  ligatures: false,
)
// GAP INCREASED HERE: 0.55em provides better readability over 0.35em
#set par(leading: 0.55em, justify: false)

// 3. Read order.txt & compute line counts / resolved dependency IDs
#let make_title(filename) = {
  filename.split("/").last()
}

#let parse_entries() = {
  let raw_list = ()
  let id_map = (:)
  for raw_line in read("order.txt").split("\n") {
    let line = raw_line.trim()
    if line == "" or line.starts-with("//") or line.starts-with("#") { continue }
    let parts = line.split(regex("[\\s,]+")).filter(p => p != "")
    let file = parts.first()
    let raw_deps = parts.slice(1)
    let target = if file.contains(".") { file } else { file + ".cpp" }
    let clean_title = make_title(target)
    let stem = clean_title.split(".").first()
    let idx = raw_list.len() + 1
    let id = if idx < 10 { "0" + str(idx) } else { str(idx) }
    let code_text = read("codes/" + target).trim(at: end)
    let line_cnt = if code_text == "" { 0 } else { code_text.split("\n").len() }
    id_map.insert(target, id)
    id_map.insert(clean_title, id)
    id_map.insert(stem, id)
    id_map.insert(file, id)
    id_map.insert(str(idx), id)
    raw_list.push((
      id: id,
      target: target,
      clean_title: clean_title,
      raw_deps: raw_deps,
      code: code_text,
      lines: line_cnt,
    ))
  }
  raw_list.map(e => {
    let deps = e.raw_deps.map(d => id_map.at(d, default: id_map.at(d + ".cpp", default: d)))
    (..e, deps: deps)
  })
}

#let entries = parse_entries()

// 4. KACTL-style Headings (Filename left, line count right, black pill)
#set heading(numbering: none)
#show heading.where(level: 1): it => context {
  let idx = query(heading.where(level: 1).before(it.location(), inclusive: false)).len()
  let lc = if idx < entries.len() { str(entries.at(idx).lines) + " lines" } else { "" }
  block(
    width: 100%,
    fill: black,
    inset: (x: 3pt, y: 2pt),
    above: 3pt,
    below: 2pt,
    sticky: true,
    grid(
      columns: (1fr, auto),
      align: (left + horizon, right + horizon),
      text(font: serif_fonts, fill: white, weight: "bold", size: 9pt, it.body),
      text(font: mono_fonts, fill: white, size: 6pt, lc),
    ),
  )
}

// 5. Pure white code blocks (exact character fit, whitespace-only wrapping)
#show raw.where(block: true): it => context {
  let char_w = measure(text(font: mono_fonts, size: 10pt, ligatures: false, "0")).width
  let fitted_size = 10pt * (col_width / (target_chars * char_w)) * 0.995
  set text(size: fitted_size)
  set par(linebreaks: "simple")
  block(
    width: 100%,
    above: 1.5pt,
    below: 1.5pt,
    it,
  )
}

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
      [#(entry.id + ". " + entry.clean_title) #box(width: 1fr, repeat[.]) #page_num],
    )
    if i < headings.len() {
      items.push(link(headings.at(i).location(), line_item))
    } else {
      items.push(line_item)
    }
  }

  // Cast float to integer so slicing works without compilation errors
  let half = int(calc.ceil(items.len() / 2))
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
#{
  for entry in entries {
    let base_title = entry.id + ". " + entry.clean_title
    let title = if entry.deps.len() > 0 {
      [#base_title \[#entry.deps.join(", ")\]]
    } else {
      [#base_title]
    }
    heading(level: 1, title)
    raw(entry.code, lang: "cpp", block: true)
  }
}