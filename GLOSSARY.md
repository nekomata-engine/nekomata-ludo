# nekomata

What each word means here, and what it is deliberately not. A word of the language, such as **Tool** or
**Pixel image**, is in [ludo's glossary](https://github.com/ludo-lang/ludo/blob/main/GLOSSARY.md).

**Palette**:
The ordered list of named colours that a game draws with. Code asks for a colour by name, and the sprites
follow.

**Palette slot**:
One colour of a palette, with its name.
_Avoid_: slot alone (a place for saved bytes, in ludo)

**Painted colour**:
The colour that a palette slot has in the PNGs. A palette slot without one is for code only.

**Off-palette pixel**:
A pixel whose colour is no palette slot's painted colour. It is drawn as it was painted.

**Colour ramp**:
A run of neighbouring palette slots whose colours step evenly from the first to the last.

**Tools window**:
The program in which an author edits the files of one game, with a tab for each kind of file.
_Avoid_: editor for the whole window (that is one tab)

**Swatch**:
The picture of one palette slot in the tools window: its colour, its painted colour in a band, and its name.

**Preview**:
A cell of one of the game's PNGs in the tools window, twice: as it was painted, and with the palette.

**Read-only file**:
A file that the tools show and never write, because it has something in it that they do not understand.
