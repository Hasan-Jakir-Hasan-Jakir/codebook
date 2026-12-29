// Cover page module (imported by main.typ)

#let render(
  team_name: "MBSTU_Vangachora",
  university: "Mawlana Bhashani Science and Technology University",
  members: ("Mahmud Un Naby Saikat", "Hasan Jakir", "Md Asaduzzaman"),
  logo: "/assets/Logo_Of_MBSTU.png",
  flipped: false,
) = {
  page(
    paper: "a4",
    flipped: flipped,
    margin: 1cm,
    header: none,
    footer: none,
    numbering: none,
    background: none,
  )[
    #set text(
      font: ("TeX Gyre Heros", "Liberation Sans"),
      size: 10pt,
    )

    #align(center + horizon)[
      #set par(spacing: 0pt)
      #set block(spacing: 0pt)

      #if type(logo) == str {
        image(logo, width: 6.8cm)
      } else if logo != none {
        logo
      }

      #v(0.5cm)

      #text(size: 14.4pt, university)

      #v(1.6cm)

      #text(size: 24.88pt, weight: "bold", team_name)

      #v(0.6cm)

      #text(
        size: 12pt,
        if type(members) == array { members.join(", ") } else { members },
      )
    ]
  ]
}