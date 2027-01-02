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
A pixel whose colour is no palette slot's painted colour. It is drawn as it was painted. Its colour is *off the
palette*.

**First palette**:
The one that the tools window makes for a game that has no `palette.ludo`: from the colours of its PNGs, or
Pico-8's sixteen. It is no file until the author changes it or asks for the file.
_Avoid_: default palette

**Colour ramp**:
A run of neighbouring palette slots whose colours step evenly from the first to the last.

**Tools window**:
The program in which an author edits the files of one game, with a tab for each kind of file.
_Avoid_: editor for the whole window (that is one tab)

**Swatch**:
The picture of one palette slot in the tools window: its colour, its painted colour in a band, and its name.

**Preview**:
A cell of one of the game's PNGs in the tools window, twice: as it was painted, and with the palette.

**Dial**:
A round control of the tools window that sets one number.
_Avoid_: encoder (nekomata's word for it), knob

**Lightness**:
How bright a colour looks, from 0 for black to 100 for white. Pure yellow has 97 and pure blue 45, though both
have the value 100. Its dial says *light*.
_Avoid_: brightness, value (that is the V of HSV)

**Greyscale**:
The view of the swatches in which each is the grey of its lightness. It changes no colour of the palette.

**Read-only file**:
A file that the tools show and never write, because it has something in it that they do not understand.

**Sprite sheet**:
The game's `sprites.png`, cut into equal square cells that are counted from 1. There is one, as in nekomata.

**Animation**:
A named, ordered list of animation frames, played back over time. It starts over or stays on its last frame.
_Avoid_: clip, sequence

**Animation frame**:
One step of an animation: a sprite of the sheet, shown for a time of its own.
_Avoid_: frame alone (that is ludo's: one turn of the program), key

**Animation event**:
A name on an animation frame, for a moment that the game reacts to, such as a footstep.
_Avoid_: event alone, trigger, callback

**Animation player**:
What plays one animation at a time for one character, and keeps the time of it.
_Avoid_: animator, state machine

**Animation file**:
The animations of one character or object, in one file that the animation editor writes.

**Animation editor**:
The tab of the tools window in which an author makes animations from cells of the sprite sheet, and sees them
play as the game will play them. It paints no pixels.
_Avoid_: sprite editor
