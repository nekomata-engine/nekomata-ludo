# The Palette tab

The **tools window** works on the files of one game. Its tab *Palette* changes the game's **palette**: the
list of named colours in `palette.ludo`, which both the code and the sprites follow. Your PNGs are never
written. They stay your paint program's files.

![The Palette tab on Rooftops. Of ten swatches dark_blue is selected, and its colour was changed to 2f6f62, a green. The band at the right of its swatch has its painted colour, 1d2b53. In the middle the cat is dark blue as it was painted and green with the palette. At the right are the colour's name, its hex value and the dials H, S, V and light.](palette-tab.png)

- [Start](#start)
- [Mouse and keys](#mouse-and-keys)
- [Change a colour](#change-a-colour)
- [Colour ramps and greyscale](#colour-ramps-and-greyscale)
- [Add, delete, move and rename colours](#add-delete-move-and-rename-colours)
- [The preview](#the-preview)
- [Colours that are off the palette](#colours-that-are-off-the-palette)
- [The first palette](#the-first-palette)
- [Saving, undo and your text editor](#saving-undo-and-your-text-editor)
- [The file](#the-file)

## Start

Give the tools the folder that has your game's `palette.ludo`, and start the game beside them, in another
terminal:

```sh
ludo tool tools.ludo my_game/
ludo my_game/my_game.ludo
```

1. Click a **swatch**. Each is one **palette slot**, with its colour and its name.
2. Drag the dial *H* up or down.
3. Let go. The game has the new colour within a second, in what its code draws and in its sprites.

That is so on Linux. On Windows the tools are **untested**: nobody has tried them there yet. A game on Windows
shows the new colours when it is started again. In a browser there are no tools, and a game has the colours
that it was built with.

The game needs the library `nekomata` in `libs/`, which makes colours of the palette slots. Without it the tab works,
and says in red that the file will not compile. How a game draws with its palette is in
[`nekomata.ludo`](../libs/nekomata/nekomata.ludo).

## Mouse and keys

| Mouse or key | What it does |
|---|---|
| Click a swatch | Selects its palette slot |
| Drag a swatch to another | Moves the palette slot to that place |
| Alt and an arrow key | Moves the selected palette slot by one place, or by a row |
| Shift and a click on a swatch | Makes a colour ramp from the selected palette slot to that one |
| L | Greyscale, on and off |
| Ctrl+Z | Takes back the last change |
| Click the hex value, or the name | Opens it for typing |
| Drag a dial up or down, or the wheel over it | Turns it |
| Ctrl while a dial turns | Turns it finely |
| Shift while a dial turns | Goes from one round number to the next |
| Double click on a dial | Opens a field for its number |
| Right click on a dial | Gives it the painted colour's number |
| Click a pixel of the preview | Selects the palette slot of its colour |

In a field, Enter takes what you typed, and Escape or a click elsewhere leaves everything as it was. What
can never become right, such as a seventh digit of a colour, is not taken, and the reason is beside the field.
While a field is open, letters are only letters: L and Ctrl+Z wait.

## Change a colour

A swatch shows the colour of its palette slot, and in a band at its right its **painted colour**: the one that it has in
the PNGs. A line through the band says that there is none, and the palette slot is for code only. With up to
64 colours the names are on the swatches. With more there is no room, and only the name of the selected one is shown,
at the right.

**Hex.** Click the value, type six digits such as `f0a050`, and press Enter. A `#` before them does no harm.

**Dials.** *RGB* and *HSV* choose what the first three set. The fourth is always there.

| Dial | From 0 to | Shift goes by |
|---|---|---|
| *R*, *G*, *B*: red, green, blue | 255 | 17, which is `00`, `11`, `22` and so on in hex |
| *H*: hue | 359 | 15 |
| *S*, *V*: saturation, value | 100 | 5 |
| *light*: **lightness** | 100 | 5 |

Lightness is how bright a colour looks, from black to white. The value does not say that: pure yellow and pure
blue both have the value 100, and the lightness 97 and 45. Turning *light* keeps the hue. Where no screen
has a colour that strong and that light, it fades.

A few turns of the wheel in a row are one change. It ends half a second after the last of them, or as soon as you
do anything else, and only then it is saved.

A grey has no hue. For as long as the palette slot stays selected, the dials remember the one that it had: turn
saturation, value or light to an end and back, and the hue is there again.

**Reset to painted** gives the palette slot its painted colour again. A right click on a dial does that for one
number.

## Colour ramps and greyscale

A **colour ramp** is a run of neighbouring palette slots whose colours step evenly:

1. Select the swatch at one end.
2. Hold Shift and click the swatch at the other end.

The palette slots between take the colours from one end to the other, and the two ends keep theirs. If there are none
between, the tab says so: *Insert* makes some first.

The colours go straight from one end to the other, so two hues far apart pass through duller ones. For a ramp
that shifts its hue, set a colour in the middle and make two ramps.

**Greyscale** shows each swatch as the grey of its lightness, so that you see whether the steps are even. It is
only a view. The palette keeps its colours, and the bands show the painted ones as they are.

## Add, delete, move and rename colours

- **Add** puts a palette slot at the end, and **Insert** one after the selected. It has the colour of the one
  before it, no painted colour, and a name with a number, such as `colour_11`. A palette has 256 colours at
  most.
- **Delete** takes the selected palette slot away. Its pixels in the PNGs are then off the palette and drawn as they
  were painted. One always stays.
- **To move a palette slot**, drag its swatch to another's place, or hold Alt and press the arrow keys. While a
  key is held it moves on, and all of that is one change. Code asks for colours by name, so nothing in the game
  changes.
- **To rename a palette slot**, click its name. A name has letters from a to z, digits and `_`, begins with no digit and has
  40 letters at most. It can be no word of ludo's own, and not the name that another
  palette slot has.

The tools do not touch your code. When you delete or rename a colour that the game uses, its compile errors
in the terminal name each place, and the game shows the first of them over its picture. It goes on as it was
until you have changed them all. The tab says which name to look for, also when Ctrl+Z takes one away.

## The preview

The **preview** in the middle is one cell of one of the game's PNGs, twice: as it was painted, and with the
palette. It follows each change while you make it.

- The arrows beside *sprite* go to the next cell that has something in it. The number is the one that a sheet of
  the library gives it, with cells of that size.
- The arrows beside the PNG's name go to the next PNG. Those in `libs/` are left out. Of more than 128
  only the first 128 are read, and the tab says so.
- *-* and *+* choose the size of a cell, from 8 to 128 pixels, as no PNG says it. The tools remember it for the next start.
- A click on a pixel, in either picture, selects its palette slot. Where two have the same painted colour, its
  pixels belong to the first.
- A red cross marks an **off-palette pixel**: no palette slot has its colour as the painted one.

Save a PNG in your paint program, and the preview has it within a second. A PNG that cannot be read is named in red
and left out until it can be, and so is one whose path is too long for the tools.

## Colours that are off the palette

Below the preview are the colours of all the PNGs that no palette slot has as its painted colour, the most used first.
*add* with a colour's number makes a palette slot of it at the end. So a new colour joins in: paint with it, save the
PNG, and click.

## The first palette

![The Palette tab on Rooftops without its palette.ludo. It says "This folder has no palette.ludo" and "These are the colours of its PNGs. The first change makes the file." Four swatches are there: dark_blue, peach, red and pink. Above the preview is the button "Make the file".](first-palette.png)

A game without a `palette.ludo` gets a **first palette** from the colours of its PNGs, the most used first.
See-through pixels do not count. A colour of Pico-8's has its usual name, and any other is `colour_` and its
number.

- With more than 256 colours, it takes the 256 used most, and says so.
- With more than 128 PNGs, it takes the colours of the first 128, and says so.
- Without a PNG, it is Pico-8's sixteen, for code only.

Nothing is written until you change something or press *Make the file*.

## Saving, undo and your text editor

Each finished change is saved at once: a drag when you let go, a typed value with Enter, a button, a move, a
ramp, or a run of wheel turns when it ends. When the file cannot be written, the tab says *not saved* in red and keeps the change. Nothing is lost, and
the next change saves both.

Ctrl+Z takes back one change after the other, up to 64, and saves too. In the middle of a drag, or of a run of
wheel turns, it takes back that one.

You can edit `palette.ludo` in a text editor while the tab is open. **The file on the disk always wins.**
Within a second the tab shows what you saved there and says that it read the file again. A change that
was not finished or not saved in the tab is dropped then, and Ctrl+Z starts afresh. When you delete the file,
the tab shows a first palette in its place, and does not write it by itself.

While the file is there and cannot be read, the tab keeps what it shows, says so, and changes nothing. It goes on
where it was when the file can be read again, unless somebody else saved it in the meantime.

## The file

```ludo
use "nekomata"

pub const SLOTS: [2]nekomata.PaletteSlot = {
  { name = "dark_blue", painted = 0x1d2b53, colour = 0x2f6f62 },
  { name = "glow",                          colour = 0xffa300 },
}

pub fn dark_blue() -> $.Color  nekomata.colour(SLOTS[0]) end
pub fn glow() -> $.Color       nekomata.colour(SLOTS[1]) end
```

The tools read this form, with any spacing and with comments. They write the whole file, in this spacing and
without the comments.

A file with anything else in it is a **read-only file**: the tab shows what it could read, with the line and the
reason, and never writes it. Take out what it names, and the tab can change the palette again within a second.
