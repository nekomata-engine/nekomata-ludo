# A library for each table of nekomata

This repository is an experiment: can ludo replace the Lua and the Rust of nekomata? So nekomata is the
reference, and we differ from it only where ludo leaves no other way. Its games find each part of the engine in
a table of its own, such as `anim`, `synth` and `song`. Here each such part that gets built becomes a library
of its own, with the table's name, beside `nekomata`. The first is `anim`.

## Considered options

- **All in `nekomata`.** A game would copy one folder. But all that a game may name has to be in the library's
  root file, which has more than 500 lines with no synth, songs or animations in it.

## Consequences

- A game copies the folders that it uses. A library that uses another makes its games copy both, so a part uses
  none where it can: `anim` needs nothing of `nekomata`.
- Each library has a version line of its own.
- What `nekomata` has today stays there until somebody decides to split it.
- A feature that nekomata lacks is decided for nekomata first. What ludo cannot do yet gets a ticket in ludo.
