// Formatter and coloring scheme for the `documents/` folder

#let default_ext = ".txt"
#let target_chars = 48
#let leading = 0.55em

#let colors = (
  heading_bg: black,
  heading_fg: white,
  toc_fg: black,
  sub_bg: luma(210),
  sub_fg: black,
  key_fg: rgb("#0F766E"),
  warn_fg: rgb("#B91C1C"),
  cmd_fg: rgb("#6B21A8"),
  note_fg: rgb("#6B7280"),
  foreground: black,
)

#let toc_title(entry) = {
  if entry.clean_title.ends-with(".txt") {
    entry.clean_title.slice(0, -4)
  } else {
    entry.clean_title
  }
}

#let render_heading(entry, heading_body, doc) = {
  let lc = str(entry.lines) + " lines"
  block(
    width: 100%,
    fill: colors.heading_bg,
    inset: (x: 3pt, y: 2pt),
    above: 3pt,
    below: 2pt,
    sticky: true,
    grid(
      columns: (1fr, auto),
      align: (left + horizon, right + horizon),
      text(font: doc.serif_fonts, fill: colors.heading_fg, weight: "bold", size: 9pt, heading_body),
      text(font: doc.mono_fonts, fill: colors.heading_fg, size: 6pt, lc),
    ),
  )
}

#let is_section_header(trimmed) = {
  trimmed.starts-with("===") and trimmed.ends-with("===") and trimmed.len() >= 6
}

#let is_code_or_json(line, trimmed) = {
  trimmed.starts-with("$ ") or trimmed.starts-with("{") or trimmed.starts-with("}") or trimmed.starts-with("]") or (trimmed.starts-with("[") and not trimmed.starts-with("[ ]")) or trimmed.starts-with("\"")
}

#let render_line(line) = {
  let trimmed = line.trim()
  if trimmed == "" {
    none
  } else if trimmed.starts-with("//") or trimmed.starts-with("# ") {
    text(fill: colors.note_fg, raw(line))
  } else if trimmed.starts-with("! ") {
    text(fill: colors.warn_fg, weight: "bold", raw(line))
  } else if trimmed.starts-with("[ ] ") {
    let lead_len = line.len() - trimmed.len()
    let indent = line.slice(0, lead_len)
    let rest = trimmed.slice(4)
    [#raw(indent)#text(fill: colors.key_fg, weight: "bold", raw("[ ] "))#text(fill: colors.foreground, raw(rest))]
  } else if is_code_or_json(line, trimmed) {
    text(fill: colors.cmd_fg, raw(line))
  } else {
    let colon_idx = line.position(":")
    let has_key = (
      colon_idx != none
        and colon_idx >= 1
        and colon_idx <= 22
        and not trimmed.starts-with("\"")
        and not line.starts-with(" ")
        and not line.slice(0, colon_idx).contains("http")
    )
    if has_key {
      let key_part = line.slice(0, colon_idx + 1)
      let rest_part = line.slice(colon_idx + 1)
      [#text(fill: colors.key_fg, weight: "bold", raw(key_part))#text(fill: colors.foreground, raw(rest_part))]
    } else {
      text(fill: colors.foreground, raw(line))
    }
  }
}

#let render(entry, state, doc) = {
  let base_title = entry.id + ". " + entry.clean_title
  let title = if entry.deps.len() > 0 {
    [#base_title \[#entry.deps.join(", ")\]]
  } else {
    [#base_title]
  }

  show heading.where(level: 1): it => render_heading(entry, it.body, doc)
  heading(level: 1, title)

  context {
    let char_w = measure(text(font: doc.mono_fonts, size: 10pt, ligatures: false, "0")).width
    let fitted_size = 10pt * (doc.col_width / (target_chars * char_w)) * 0.995
    show raw: set text(font: doc.mono_fonts, size: fitted_size, ligatures: false)
    set text(font: doc.mono_fonts, size: fitted_size, fill: colors.foreground)
    set par(leading: leading, justify: false, linebreaks: "simple")

    let lines = entry.content.split("\n")
    let chunk = ()

    for line in lines {
      let trimmed = line.trim()
      if is_section_header(trimmed) {
        if chunk.len() > 0 {
          block(width: 100%, above: 0.5pt, below: 0.5pt, {
            for (i, item) in chunk.enumerate() {
              if i > 0 { linebreak() }
              item
            }
          })
          chunk = ()
        }
        let sec_title = trimmed.trim("=").trim()
        block(
          width: 100%,
          fill: colors.sub_bg,
          inset: (x: 2.5pt, y: 1.4pt),
          above: 3pt,
          below: 1.5pt,
          sticky: true,
          {
            show raw: set text(
              font: doc.serif_fonts,
              size: 7pt,
              fill: colors.sub_fg,
              weight: "bold",
            )
            raw(sec_title)
          },
        )
      } else if trimmed == "" {
        if chunk.len() > 0 {
          block(width: 100%, above: 0.5pt, below: 1.2pt, {
            for (i, item) in chunk.enumerate() {
              if i > 0 { linebreak() }
              item
            }
          })
          chunk = ()
        }
      } else {
        let rendered = render_line(line)
        if rendered != none {
          chunk.push(rendered)
        }
      }
    }

    if chunk.len() > 0 {
      block(width: 100%, above: 0.5pt, below: 1.5pt, {
        for (i, item) in chunk.enumerate() {
          if i > 0 { linebreak() }
          item
        }
      })
    }
  }
}

#let style = (
  name: "documents",
  default_ext: default_ext,
  colors: colors,
  toc_title: toc_title,
  prepare: none,
  render_heading: render_heading,
  render: render,
)
