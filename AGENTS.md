# nekomata, in ludo

A game library written in ludo, and the home of its tools. `README.md` says how to build, test and work on
ludo at the same time.

- `libs/nekomata/`: the library. `nekomata.ludo` declares all that a game may name; the other files hold the
  longer parts. A game copies this folder, so it uses nothing outside it.
- `libs/anim/`: the library that plays animations, which uses no other. `anim.ludo` declares all that a game
  may name, `playback.ludo` has the functions that take the time, and `player.ludo` the player on top of them.
  `frame_at`, `starts_between` and `round_ms` are for the Animation tab alone, and stay here so that it plays what
  a game plays.
- `examples/animation/`: a game that shows `anim`. Its `libs/` has copies: `make copies` after a change to a
  library.
- `libs/precise/`: ludo's own library for maths, which the tools use. It is a copy: change it in ludo.
- `tools.ludo` and `tools/`: the tools window, a program of its own. `tools/window/` has its colours and its
  controls, and knows nothing of palettes. `tools/palette/` has the Palette tab: `palette.ludo` is a palette in
  hand, `palette_document.ludo` has its commands and undo, `palette_file.ludo` reads and writes its file,
  `palette_editor.ludo` is what the tab has open and saves it, `palette_frame.ludo` has the tab's turns in a
  frame, `palette_layout.ludo` says where everything is, `colours.ludo` has the maths of colours,
  `palette_tab.ludo` has the input and the drawing of the whole tab, and the other files have a part of it each,
  such as the dials. `palette_run.ludo` says when a run of wheel turns or of a held key ends. `preview.ludo` says
  which sprite is shown, `preview_colours.ludo` colours it, and `preview_view.ludo` draws it.
  `tools/open_file.ludo` has what every editor does with its file: it finds what another program did to it, writes
  it and tells the author. `tools/changes.ludo` has what undo keeps. Both know nothing of palettes.
  `tools/animation/` has the Animation tab: `animations.ludo` is an animation file in hand, `animation_file.ludo`
  reads and writes it, `animation_document.ludo` has it with what is selected and its undo, `animation_commands.ludo`
  changes whole animations, `animation_editor.ludo` is what the tab has open and saves it, `animation_turn.ludo` has
  the tab's turns in a frame, `animation_layout.ludo` says where everything is, `animation_tab.ludo` calls the parts,
  and each part has a file with its input and its drawing: `animation_files.ludo` the list, `animation_band.ludo` what
  plays, `animation_actions.ludo` the buttons that change whole animations, `animation_name.ludo` a name that is
  typed, `animation_file_actions.ludo` the buttons that make, rename and delete a file, `animation_file_name.ludo` its
  name as it is typed, `animation_ruler.ludo`, `animation_rows.ludo`, `animation_blocks.ludo` the blocks of a row,
  `animation_drag.ludo` what the mouse does on them, `animation_event.ludo` an animation event's name that is typed,
  `animation_block_commands.ludo` the changes of one animation frame, `animation_cells.ludo` the sprite sheet, whose
  place and zoom `sheet_view.ludo` has, and `animation_text.ludo`.
  `animation_sheet.ludo` reads and recolours the sheet for all of them, and `animation_add_frames.ludo` is the command
  that a click on a cell gives. ludo cannot clip. So the sheet, which is moved and zoomed in its panel, is drawn into an
  image as large as the panel. The blocks are boxes and words, and `animation_blocks.ludo` cuts each or leaves it out.
  `timeline.ludo` has the maths of the time axis.
  `tools/scan.ludo` reads the words and numbers of a file's source for both editors, and `tools/names.ludo` says
  what can be a name. `tools/art.ludo` finds the game's PNGs and hears of their changes, and
  `tools/art_colours.ludo` counts their colours. `tools/editors.ludo` is the one value with what every
  tab has open. The scripts in `tools/` are the repository's: `check-window.py` plays the tools and a game in two
  real windows, for `make window-check`.
- `docs/palette-tab.md` and `docs/animation-tab.md`: the manuals of the two tabs, for authors.
- `tests/`: `nekomata.ludo` and `anim.ludo` are the libraries' own test programs. `test_library.c` plays them,
  the example and each mistake that stops with a message, and `test_reload.c` saves files while a game runs.
  `test_tools.c` plays the tools with scripted hands over a folder in memory, in the words of `tools_play.h`.
  Each `test_tools_*.c` beside it is built and run without a line in a makefile. All use ludo's test host.
- `LUDO_COMMIT`: the commit of ludo that the tests are built from.

## Before you…

- **design anything** → nekomata is the reference: the same abilities, in ludo's own style. Differ only where
  ludo leaves no other way, and add or drop nothing for ludo alone. Each of nekomata's tables becomes a library
  of its own: `docs/adr/0001-a-library-for-each-table-of-nekomata.md`
- **write ludo** → `.deps/ludo/.agents/skills/ludo/SKILL.md` (after `make ludo`), and ludo's
  `docs/spec/` for what a call does
- **write C in `tests/`** → `.deps/ludo/docs/agents/c-standard.md`
- **name something** → `GLOSSARY.md` here, then ludo's
- **add to a library** → ludo's own syntax or a `$.` call comes first: no wrapper that only renames one.
  A function gets in when a real game needs it. A call that can only be a mistake stops with a message that
  names the function, and has a row in `test_library.c`
- **add to the tools** → a control knows nothing of what it stands for. Input changes what is open, drawing
  changes nothing. A new editor takes `tools/open_file.ludo` and `tools/changes.ludo`, as the Palette tab
  does. A change to a palette is a command in `palette_document.ludo`, and one to animations is made between
  `begin_change` and `finish_change` of `animation_document.ludo`. Each feature has a file of its own where it can,
  as `palette_hex.ludo` has, and a play in `tests/`. What an author sees of it goes in the tab's manual in `docs/`
- **change a library** → raise its version line if that version has a tag. Never edit a game's copy
- **look for a ticket** → they are in this repository; the palette editor is nekomata-engine/nekomata-ludo#2.
  Its spec, and tickets for the language, are in `ludo-lang/ludo`. Write issue numbers in full, as the
  history here does
