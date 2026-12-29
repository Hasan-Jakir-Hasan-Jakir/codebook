#import "layout.typ"
#import "page.typ" as cover

// Shared metadata & resources (edit here to update both cover and TRD)
#let team_name = "MBSTU_Vangachora"
#let university = "Mawlana Bhashani Science and Technology University"
#let members = ("Mahmud Un Naby Saikat", "Hasan Jakir", "Md Asaduzzaman")
#let logo_path = "/assets/Logo_Of_MBSTU.png"
#let order_file = "order.txt"

#set document(title: team_name, author: members)

// 0. Cover page
#cover.render(
  team_name: team_name,
  university: university,
  members: members,
  logo: logo_path,
)

// 1. Load each folder's style/colorer from `styles/<folder>.typ`
//    (compile error if any folder in order.txt has no style file)
#let load_folder_style(folder) = {
  import "../styles/" + folder + ".typ" as mod
  mod.style
}

#let folders = layout.discover_folders(order_file, load_folder_style)

// 2. Apply global PDF layout (portrait A4, 3 columns, symmetric header, dividers)
#show: layout.apply.with(
  team_name: team_name,
  reset_page_num: true,
)

// 3. Parse entries, prepare per-folder state, and render TOC + sections
#let doc = layout.make_doc(team_name)
#let entries = layout.parse_entries(order_file, folders)
#let folder_states = layout.prepare_folders(entries, folders)

#layout.render_toc(entries, folders)
#layout.render_sections(entries, folders, folder_states, doc)