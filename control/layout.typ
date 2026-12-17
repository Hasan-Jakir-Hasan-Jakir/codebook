// Global PDF structure, page geometry, entry parsing, TOC, and line-level 4-column packer

// Standard CP monospace fonts matching the reference image
#let mono_fonts = (
  "Consolas",
  "Courier New",
  "Liberation Mono",
  "DejaVu Sans Mono",
)

// Standard KACTL serif font for headers/titles
#let serif_fonts = ("Linux Libertine O", "Times New Roman")

// Clean sans-serif stack for corner identity block and page numbers
#let sans_fonts = ("DejaVu Sans", "Liberation Sans", "Noto Sans")

// Page geometry for dense 4-column A4 Landscape (297mm x 210mm)
#let margin_x = 4.5mm
#let margin_top = 9.0mm
#let margin_bottom = 4.5mm
#let col_gutter = 2.4mm
#let col_width = (297mm - 2 * margin_x - 3 * col_gutter) / 4
#let col_h = 210mm - margin_top - margin_bottom

// Top-left single-sided staple clearance & Nested Corner Title Block (Arrangement 2)
#let staple_h = 14mm              // Total vertical drop at top of Column 1 on every page
#let staple_left_clear = 13mm     // Blank left staple zone (4.5mm margin + 13mm = 17.5mm from paper edge)
#let logo_size = 10.5mm           // Circular MBSTU crest diameter anchored flush-right in Col 1
#let corner_gap = 1.8mm           // Breathing space between title block's bottom rule and Col 1 code
#let col_safety = 0.5pt           // Sub-pixel rounding guard so grids never spill onto blank pages

// Top-right header hairline width (3*col_width + 2*col_gutter = Cols 2–4; set to `col_width` for Col 4 only)
#let header_rule_w = 3 * col_width + 2 * col_gutter

#let make_doc(team_name) = (
  team_name: team_name,
  mono_fonts: mono_fonts,
  serif_fonts: serif_fonts,
  col_width: col_width,
)

// Helper: self-contained Column 1 Nested Corner Title Block (Staple -> Text -> Logo)
// Helper: self-contained Column 1 Nested Corner Title Block (Staple -> Text -> Logo)
#let render_corner_title(team_name, university, logo_path) = {
  block(
    width: col_width,
    height: staple_h - corner_gap,
    stroke: (bottom: 0.6pt + black),
    inset: (bottom: 1.0mm),
    above: 0pt,
    below: 0pt,
  )[
    #set text(font: sans_fonts, fill: black)
    #grid(
      columns: (staple_left_clear, 1fr, logo_size),
      rows: (1fr,),
      column-gutter: (0pt, 2mm),
      align: (left, left + horizon, right + horizon),
      [],
      stack(
        dir: ttb,
        spacing: 5.5pt,
        text(size: 8.5pt, weight: "bold", team_name),
        {
          set text(size: 5.5pt, weight: "regular", fill: luma(60))
          set par(leading: 1.6pt, justify: false)
          university
        },
      ),
      if logo_path != none {
        image(logo_path, width: logo_size, height: logo_size, fit: "contain")
      },
    )
  ]
}

// Helper: measure content strictly constrained to one column width
#let measure_col_box(content) = {
  measure(block(width: col_width, above: 0pt, below: 0pt, inset: 0pt, content)).height
}

// Helper: render a line range [start, end) of a `kind: "raw"` atom
#let render_raw_slice(atom, start, end, highlight: true) = {
  set raw(tab-size: atom.tab_size, theme: if highlight { atom.theme } else { none })
  set text(
    font: atom.fonts,
    size: atom.code_size,
    weight: "regular",
    ligatures: false,
  )
  show raw: set text(
    font: atom.fonts,
    size: atom.code_size,
    weight: "regular",
    ligatures: false,
  )
  set par(leading: atom.leading, justify: false, linebreaks: "simple")

  show raw.where(block: true): it => {
    let sliced = if highlight {
      let n = it.lines.len()
      it.lines.slice(calc.min(start, n), calc.min(end, n))
    } else {
      it.lines
    }
    block(
      width: 100%,
      above: 0pt,
      below: 0pt,
      stack(
        dir: ttb,
        spacing: atom.leading,
        ..sliced.map(ln => if ln.text.trim() == "" { hide("0") } else { ln }),
      ),
    )
  }

  if highlight {
    (atom.post_process)(raw(atom.content, lang: atom.lang, block: true))
  } else {
    let sub_text = atom.lines
      .slice(start, end)
      .map(ln => if ln.trim() == "" { "0" } else { ln })
      .join("\n")
    raw(sub_text, lang: none, block: true)
  }
}

// Helper: minimum height required to start a sticky heading/subheading with its first body line
#let min_group_height(atoms, i) = {
  let j = i
  let total = 0pt
  let prev_below = 0pt
  while j < atoms.len() {
    let a = atoms.at(j)
    let gap = if j == i { 0pt } else { calc.max(prev_below, a.at("above", default: 0pt)) }
    if a.at("kind", default: "block") == "raw" {
      if a.lines.len() > 0 {
        total += gap + measure_col_box(render_raw_slice(a, 0, 1, highlight: true))
      }
      break
    } else {
      let mbody = a.at("measure_body", default: a.body)
      total += gap + measure_col_box(mbody)
      prev_below = a.at("below", default: 0pt)
      if not a.at("sticky", default: false) {
        break
      }
      j += 1
    }
  }
  total
}

// Helper: build TOC atom(s), splitting into multiple column-sized tables if TOC exceeds Column 1
#let make_toc_table(chunk_items) = {
  let half = int(calc.ceil(chunk_items.len() / 2))
  let left_items = chunk_items.slice(0, half)
  let right_items = chunk_items.slice(half)
  {
    set text(font: serif_fonts, size: 6.3pt, weight: "bold", fill: black)
    table(
      columns: (1fr, 1fr),
      stroke: none,
      inset: (x: 2pt, y: 2pt),
      table.vline(x: 1, start: 0, stroke: 0.5pt + black),
      stack(dir: ttb, spacing: 0.44em, ..left_items),
      stack(dir: ttb, spacing: 0.44em, ..right_items),
    )
  }
}

#let build_toc_atoms(entries, folders) = {
  let headings = query(heading.where(level: 1))
  let items = ()
  for (i, entry) in entries.enumerate() {
    let style = folders.at(entry.folder)
    let toc_title_fn = style.at("toc_title", default: e => e.clean_title)
    let toc_fg = style.at("colors", default: (:)).at("toc_fg", default: black)
    // Use "00" on pass 1 so page-number width stays stable and converges in 2 passes
    let page_num = if i < headings.len() {
      str(headings.at(i).location().page())
    } else {
      "00"
    }
    let toc_title = toc_title_fn(entry)
    let line_item = box(
      width: 100%,
      text(fill: toc_fg, [#(entry.id + ". " + toc_title) #box(width: 1fr, repeat[.]) #page_num]),
    )
    if i < headings.len() {
      items.push(link(headings.at(i).location(), line_item))
    } else {
      items.push(line_item)
    }
  }

  if items.len() == 0 {
    return ()
  }

  let atoms = ()
  let idx = 0
  let chunk_idx = 0
  while idx < items.len() {
    let limit = if chunk_idx == 0 { col_h - staple_h - col_safety } else { col_h - col_safety }
    let full_tbl = make_toc_table(items.slice(idx))
    if measure_col_box(full_tbl) <= limit {
      atoms.push((kind: "block", body: full_tbl, above: 0pt, below: 2pt, sticky: false))
      break
    }

    // Binary search largest chunk of TOC items that fits in this column
    let lo = idx + 1
    let hi = items.len() - 1
    let best = lo
    while lo <= hi {
      let mid = int((lo + hi) / 2)
      let tbl = make_toc_table(items.slice(idx, mid))
      if measure_col_box(tbl) <= limit {
        best = mid
        lo = mid + 1
      } else {
        hi = mid - 1
      }
    }
    atoms.push((kind: "block", body: make_toc_table(items.slice(idx, best)), above: 0pt, below: 2pt, sticky: false))
    idx = best
    chunk_idx += 1
  }
  atoms
}

// Helper: render one packed column's list of (gap, body) chunks with exact vertical spacing
#let render_column(chunks) = {
  let items = ()
  for (i, ch) in chunks.enumerate() {
    if i > 0 and ch.gap > 0pt {
      items.push(v(ch.gap, weak: false))
    }
    items.push(block(width: 100%, above: 0pt, below: 0pt, ch.body))
  }
  stack(dir: ttb, spacing: 0pt, ..items)
}

// Helper: extract packets emitted by render_toc() and render_sections() from `body`
#let collect_packets(node) = {
  if node == none or type(node) != content {
    return ()
  }
  if node.func() == metadata {
    let v = node.value
    if type(v) == dictionary and "_trd_kind" in v {
      return (v,)
    }
    return ()
  }
  if node.has("children") {
    let out = ()
    for child in node.children {
      out += collect_packets(child)
    }
    return out
  }
  if node.has("child") {
    return collect_packets(node.child)
  }
  if node.has("body") {
    return collect_packets(node.body)
  }
  ()
}

// Pack all atoms into 4-column pages where Column 1 on every page starts `staple_h` lower
#let pack_and_render(packets) = context {
  let atoms = ()
  for pkt in packets {
    if pkt._trd_kind == "toc" {
      atoms += build_toc_atoms(pkt.entries, pkt.folders)
    } else if pkt._trd_kind == "sections" {
      for entry in pkt.entries {
        let style = pkt.folders.at(entry.folder)
        let state = pkt.folder_states.at(entry.folder)
        let build_fn = style.at("build_atoms", default: none)
        if build_fn != none {
          atoms += build_fn(entry, state, pkt.doc)
        } else {
          atoms.push((
            kind: "block",
            body: (style.render)(entry, state, pkt.doc),
            above: 2.5pt,
            below: 2pt,
            sticky: false,
          ))
        }
      }
    }
  }

  let col_limit(cidx) = if calc.rem(cidx, 4) == 0 {
    col_h - staple_h - col_safety
  } else {
    col_h - col_safety
  }

  let all_cols = ()
  let cur_col = ()
  let used_h = 0pt
  let prev_below = 0pt

  for (i, atom) in atoms.enumerate() {
    let kind = atom.at("kind", default: "block")
    let a_above = atom.at("above", default: 0pt)
    let a_below = atom.at("below", default: 0pt)

    if kind == "raw" {
      let n = atom.lines.len()
      let line_idx = 0
      while line_idx < n {
        // Skip leading blank lines left at the top of a new column after a mid-block wrap
        if cur_col.len() == 0 and line_idx > 0 {
          while line_idx < n and atom.lines.at(line_idx).trim() == "" {
            line_idx += 1
          }
          if line_idx >= n {
            break
          }
        }

        let limit = col_limit(all_cols.len())
        let gap = if cur_col.len() == 0 { 0pt } else { calc.max(prev_below, a_above) }
        let avail = limit - used_h - gap

        // Fast path: check if all remaining lines fit
        let full_est = measure_col_box(render_raw_slice(atom, line_idx, n, highlight: false))
        let fast_cand = if full_est <= avail + 20pt {
          render_raw_slice(atom, line_idx, n, highlight: true)
        } else {
          none
        }
        let fast_h = if fast_cand != none { measure_col_box(fast_cand) } else { avail + 1pt }

        if fast_cand != none and fast_h <= avail {
          cur_col.push((gap: gap, body: fast_cand))
          used_h += gap + fast_h
          prev_below = a_below
          line_idx = n
        } else {
          let one_cand = render_raw_slice(atom, line_idx, line_idx + 1, highlight: true)
          let one_h = measure_col_box(one_cand)
          if cur_col.len() > 0 and one_h > avail {
            all_cols.push(cur_col)
            cur_col = ()
            used_h = 0pt
            prev_below = 0pt
          } else {
            // Binary search largest slice [line_idx, best) with fast unhighlighted raw
            let lo = line_idx + 1
            let hi = n - 1
            let best = lo
            while lo <= hi {
              let mid = int((lo + hi) / 2)
              let h = measure_col_box(render_raw_slice(atom, line_idx, mid, highlight: false))
              if h <= avail {
                best = mid
                lo = mid + 1
              } else {
                hi = mid - 1
              }
            }

            // Refine `best` against exact highlighted rendering so no lines are left unused
            let cand = render_raw_slice(atom, line_idx, best, highlight: true)
            let cand_h = measure_col_box(cand)
            while best > line_idx + 1 and cand_h > avail {
              best -= 1
              cand = render_raw_slice(atom, line_idx, best, highlight: true)
              cand_h = measure_col_box(cand)
            }
            if cand_h <= avail {
              while best < n {
                let next_cand = render_raw_slice(atom, line_idx, best + 1, highlight: true)
                let next_h = measure_col_box(next_cand)
                if next_h <= avail {
                  best += 1
                  cand = next_cand
                  cand_h = next_h
                } else {
                  break
                }
              }
            }

            cur_col.push((gap: gap, body: cand))
            used_h += gap + cand_h
            prev_below = a_below
            line_idx = best
            if line_idx < n {
              all_cols.push(cur_col)
              cur_col = ()
              used_h = 0pt
              prev_below = 0pt
            }
          }
        }
      }
    } else {
      let mbody = atom.at("measure_body", default: atom.body)
      let h = measure_col_box(mbody)
      let limit = col_limit(all_cols.len())
      let gap = if cur_col.len() == 0 { 0pt } else { calc.max(prev_below, a_above) }
      let needed = if atom.at("sticky", default: false) {
        min_group_height(atoms, i)
      } else {
        h
      }

      if cur_col.len() > 0 and used_h + gap + needed > limit {
        all_cols.push(cur_col)
        cur_col = ()
        used_h = 0pt
        prev_below = 0pt
        gap = 0pt
      }

      cur_col.push((gap: gap, body: atom.body))
      used_h += gap + h
      prev_below = a_below
    }
  }

  if cur_col.len() > 0 {
    all_cols.push(cur_col)
  }

  let total_pages = int(calc.ceil(all_cols.len() / 4))
  for p in range(total_pages) {
    if p > 0 {
      pagebreak(weak: true)
    }
    let c0 = if p * 4 < all_cols.len() { all_cols.at(p * 4) } else { () }
    let c1 = if p * 4 + 1 < all_cols.len() { all_cols.at(p * 4 + 1) } else { () }
    let c2 = if p * 4 + 2 < all_cols.len() { all_cols.at(p * 4 + 2) } else { () }
    let c3 = if p * 4 + 3 < all_cols.len() { all_cols.at(p * 4 + 3) } else { () }

    grid(
      columns: (col_width, col_width, col_width, col_width),
      column-gutter: col_gutter,
      align: top + left,
      pad(top: staple_h, render_column(c0)),
      render_column(c1),
      render_column(c2),
      render_column(c3),
    )
  }
}

// 1. Landscape A4, 4 manually packed columns (Col 1 shorter by staple_h), corner title & dividers
#let apply(team_name: "", university: [], logo_path: none, body) = {
  set page(
    paper: "a4",
    flipped: true,
    columns: 1,
    margin: (top: margin_top, bottom: margin_bottom, x: margin_x),
    header-ascent: 1.2mm,
    header: context {
      set text(font: sans_fonts, size: 8pt, weight: "bold", fill: black)
      let page_num = counter(page).display("1")

      align(
        right + bottom,
        block(
          width: header_rule_w,
          stroke: (bottom: 0.45pt + luma(130)),
          inset: (bottom: 1.2pt),
          align(right, page_num),
        ),
      )
    },
    background: {
      // Nested Corner Title Block in Column 1's top drop zone
      place(
        top + left,
        dx: margin_x,
        dy: margin_top,
        render_corner_title(team_name, university, logo_path),
      )

      // Static vertical column dividers
      let x1 = margin_x + col_width + col_gutter / 2
      let x2 = margin_x + 2 * col_width + 3 * col_gutter / 2
      let x3 = margin_x + 3 * col_width + 5 * col_gutter / 2

      place(
        top + left,
        dx: x1,
        dy: margin_top,
        line(angle: 90deg, length: col_h, stroke: 0.5pt + luma(150)),
      )
      place(
        top + left,
        dx: x2,
        dy: margin_top,
        line(angle: 90deg, length: col_h, stroke: 0.5pt + luma(150)),
      )
      place(
        top + left,
        dx: x3,
        dy: margin_top,
        line(angle: 90deg, length: col_h, stroke: 0.5pt + luma(150)),
      )
    },
  )

  set text(
    font: serif_fonts,
    size: 8pt,
    fill: black,
  )
  set par(leading: 0.55em, justify: false)
  set heading(numbering: none)

  let packets = collect_packets(body)
  if packets.len() > 0 {
    pack_and_render(packets)
  } else {
    body
  }
}

// 2. Discover folders referenced in order.txt and load their style modules
#let discover_folders(order_path, loader) = {
  let folders = (:)
  for raw_line in read(order_path).split("\n") {
    let line = raw_line.trim()
    if line == "" or line.starts-with("//") or line.starts-with("#") { continue }
    let file = line.split(regex("[\\s,]+")).filter(p => p != "").first()
    assert(
      file.contains("/"),
      message: order_path + " entry '" + file + "' must include a folder prefix (e.g. codes/<file>)",
    )
    let folder = file.split("/").first()
    if not (folder in folders) {
      folders.insert(folder, loader(folder))
    }
  }
  folders
}

// 3. Read order.txt & resolve multi-folder paths, line counts, and dependency IDs
#let make_title(filename) = {
  filename.split("/").last()
}

#let resolve_dep(dep, entry_folder, own_ext, folders, id_map, folder_id_map) = {
  if dep.contains("/") {
    let dep_folder = dep.split("/").first()
    let dep_ext = if dep_folder in folders {
      folders.at(dep_folder).at("default_ext", default: none)
    } else {
      none
    }
    let with_ext = if dep_ext != none and not dep.split("/").last().contains(".") {
      dep + dep_ext
    } else {
      dep
    }
    id_map.at(dep, default: id_map.at(with_ext, default: dep))
  } else {
    let fkey = entry_folder + ":" + dep
    let fkey_ext = if own_ext != none and not dep.contains(".") {
      entry_folder + ":" + dep + own_ext
    } else {
      fkey
    }
    let g_ext = if own_ext != none and not dep.contains(".") {
      dep + own_ext
    } else {
      dep
    }
    folder_id_map.at(
      fkey,
      default: folder_id_map.at(
        fkey_ext,
        default: id_map.at(dep, default: id_map.at(g_ext, default: dep)),
      ),
    )
  }
}

#let parse_entries(order_path, folders) = {
  let raw_list = ()
  let id_map = (:)
  let folder_id_map = (:)

  for raw_line in read(order_path).split("\n") {
    let line = raw_line.trim()
    if line == "" or line.starts-with("//") or line.starts-with("#") { continue }
    let parts = line.split(regex("[\\s,]+")).filter(p => p != "")
    let file = parts.first()
    let raw_deps = parts.slice(1)

    assert(
      file.contains("/"),
      message: order_path + " entry '" + file + "' must include a folder prefix (e.g. codes/<file>)",
    )
    let slash_parts = file.split("/")
    let folder = slash_parts.first()
    let raw_rel = slash_parts.slice(1).join("/")

    assert(
      folder in folders,
      message: "Unknown folder '" + folder + "' in " + order_path + " entry '" + file + "'.",
    )

    let style = folders.at(folder)
    let default_ext = style.at("default_ext", default: none)
    let raw_last = raw_rel.split("/").last()
    let rel_path = if default_ext != none and not raw_last.contains(".") {
      raw_rel + default_ext
    } else {
      raw_rel
    }
    let full_path = folder + "/" + rel_path
    let clean_title = make_title(rel_path)
    let stem = clean_title.split(".").first()
    let rel_no_ext = if raw_last.contains(".") {
      let stem_parts = raw_last.split(".")
      let base_no_ext = stem_parts.slice(0, -1).join(".")
      let prefix_parts = raw_rel.split("/").slice(0, -1)
      if prefix_parts.len() > 0 {
        prefix_parts.join("/") + "/" + base_no_ext
      } else {
        base_no_ext
      }
    } else {
      raw_rel
    }

    let idx = raw_list.len() + 1
    let id = if idx < 10 { "0" + str(idx) } else { str(idx) }
    let file_text = read("../" + full_path).trim(at: end)
    let line_cnt = if file_text == "" { 0 } else { file_text.split("\n").len() }

    // Exact path & numeric ID mappings (always authoritative)
    id_map.insert(full_path, id)
    id_map.insert(folder + "/" + rel_no_ext, id)
    id_map.insert(file, id)
    id_map.insert(str(idx), id)
    id_map.insert(id, id)

    // Non-clobbering global fallbacks for bare names
    for k in (rel_path, clean_title, stem) {
      if not (k in id_map) {
        id_map.insert(k, id)
      }
    }

    // Per-folder mappings for bare dependency names
    for k in (rel_path, clean_title, stem, raw_rel) {
      folder_id_map.insert(folder + ":" + k, id)
    }

    raw_list.push((
      id: id,
      folder: folder,
      rel_path: rel_path,
      path: full_path,
      clean_title: clean_title,
      raw_deps: raw_deps,
      content: file_text,
      lines: line_cnt,
    ))
  }

  raw_list.map(e => {
    let own_ext = folders.at(e.folder).at("default_ext", default: none)
    let deps = e.raw_deps.map(d => resolve_dep(d, e.folder, own_ext, folders, id_map, folder_id_map))
    (..e, deps: deps)
  })
}

// 4. Per-folder preparation pass
#let prepare_folders(entries, folders) = {
  let deps_by_id = (:)
  for e in entries {
    deps_by_id.insert(e.id, e.deps)
  }

  let states = (:)
  for (name, style) in folders {
    let folder_entries = entries.filter(e => e.folder == name)
    let prepare_fn = style.at("prepare", default: none)
    let st = if prepare_fn != none {
      prepare_fn(folder_entries, entries, deps_by_id)
    } else {
      (:)
    }
    states.insert(name, st)
  }
  states
}

// 5 & 6. Hand TOC and section definitions to `apply`'s unified 4-column packer
#let render_toc(entries, folders) = {
  metadata((_trd_kind: "toc", entries: entries, folders: folders))
}

#let render_sections(entries, folders, folder_states, doc) = {
  metadata((
    _trd_kind: "sections",
    entries: entries,
    folders: folders,
    folder_states: folder_states,
    doc: doc,
  ))
}