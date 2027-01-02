# nekomata, in ludo

A library with what a game needs around its rules, written in
[ludo](https://github.com/ludo-lang/ludo): a screen of the game's own pixels, screen shake and flashes,
sprites by number, players and their devices, prompts that show the right key, a pause menu, saves, and a
palette that code and sprites follow.

With it comes a tools window, also written in ludo, which changes a game's palette while the game runs.

It is an experiment beside [nekomata](https://github.com/nekomata-engine/nekomata), the engine whose
games are written in Lua, and takes its names from there.

Two games use it. Play them in your browser:
[Rooftops](https://ludo-lang.github.io/ludo/rooftops/) and
[mypong](https://ludo-lang.github.io/ludo/mypong/).

## Use it in a game

Copy the folder [`libs/nekomata`](libs/nekomata) into the `libs` folder beside your game's own file, and
write `use "nekomata"`. [`nekomata.ludo`](libs/nekomata/nekomata.ludo) begins with an example and declares
all that a game may name. The copy is yours: it changes only when you copy the folder again. Its version is
in a line of that file.

## Change a game's palette

Clone this repository, and give the tools the folder that has your game's `palette.ludo`:

```sh
ludo tool tools.ludo my_game/
```

A game without a `palette.ludo` gets a first palette from the colours of its PNGs, those in `libs/` left out.
Pico-8's colours have their usual names, and any other is `colour_` and its number. With more than 256
colours it takes the 256 used most, and without a PNG it is Pico-8's sixteen. Nothing is written until you
press *Make the file* or change something.

The tab *Palette* shows each slot with its name, its colour and, in a band at its right, its painted
colour. A click selects one. To give it another colour, click the hex value, type six digits and press
Enter. Escape leaves the colour as it was.

The four dials set red, green and blue, or hue, saturation and value, and *light*: how bright the
colour looks, from 0 for black to 100 for white. Turning it keeps the hue. Drag a dial up or down, or turn the
wheel over it. Ctrl turns finely, and Shift goes from one round number to the next. A double click opens a
field for an exact number, and a right click takes the painted colour's own. *Reset to painted* does so for
the whole colour. While the slot stays selected, turning saturation, value or light to an end and back
brings the hue back.

*Add* puts a slot at the end and *Insert* one after the selected, each with the colour of the one before it.
*Delete* takes the selected one away. A click on its name lets you type another. To move a slot, drag its
swatch to another's place, or hold Alt and press the arrow keys. Code asks for colours by name, so moving a
slot changes nothing in the game. After a deletion or a new name, the game's compile errors name the places
that still have the old one, and the game goes on as it was until you have changed them.

Hold Shift and click another swatch to make a colour ramp: the slots between it and the selected one take
evenly spaced colours, and the two keep theirs. The colours go straight from one to the other, so two hues
far apart pass through duller ones. For a ramp that shifts its hue, set a colour in the middle and make two.
*Greyscale*, or the key L, shows each swatch as the grey of its lightness, to check that the steps are even.
The palette keeps its colours, and the bands of the painted ones stay as they are.

Beside the swatches is a sprite of one of the game's PNGs, as it was painted and with the palette. Arrows
go to the next one, a click on a pixel selects its colour, and a red cross is on each pixel whose colour the
palette does not have. The PNGs are never written. Below it are the colours of all the PNGs that are off the
palette, each with a button that adds it as a slot. A colour that you paint while the tools are open is there soon
after you save the PNG.

Each change is saved at once, and on Linux a game that runs beside the tools takes it on. Ctrl+Z takes back
one change after the other, and saves too. When the file cannot be written, the tab says *not saved* and
keeps the change, and the next one is saved with it.

You can edit `palette.ludo` in a text editor at the same time. The file on the disk always wins: within a
second the tab shows what you saved there and says that it read the file again. A change that was not
finished or not saved in the tools is dropped, and Ctrl+Z starts afresh. A file that you delete is not
written again by itself: the tab shows a first palette in its place.

The tools read the form that [`nekomata.ludo`](libs/nekomata/nekomata.ludo) shows for a palette, with any
spacing and with comments. They write the whole file, in the spacing of that form and without the comments. A
file with anything else in it is read-only: it is shown with the line and the reason, and never written.

## Work on it

`make check` runs the tests on Linux on x86-64, interpreted and compiled. It needs git, make and a C
compiler that has ASan, such as gcc. The first run fetches ludo, at the commit that
[`LUDO_COMMIT`](LUDO_COMMIT) names, into `.deps/ludo`.

`make tools-test` plays the tools' tests alone, and `make tools-test TEST=play_tools_NAME` those of
`tests/test_tools_NAME.c`.

`make format` formats the C files of the tests. It needs [uv](https://docs.astral.sh/uv/).

### The library and ludo at the same time

Clone both beside each other. This tests the library over your clone of ludo as it stands, with what you
have not committed:

```sh
make check LUDO=../ludo
```

- **A change to the library that needs a change to ludo**: merge ludo's first. Then put the commit it became
  on ludo's `main` in `LUDO_COMMIT`, in the pull request here.
- **A change to ludo that breaks the library** fails ludo's checks, through the copies that Rooftops and
  mypong have. Mend the library in a pull request here, and copy it from there into the one that changes
  ludo. Merge ludo's, move `LUDO_COMMIT` to what it became, and then merge the one here.

To bring a new version to the two games, copy the folder into both in ludo's repository. Its checks fail
when the two differ:

```sh
for game in rooftops mypong; do
  rm -r ../ludo/examples/$game/libs/nekomata
  cp -r libs/nekomata ../ludo/examples/$game/libs/
done
```

### Versions

A version is a tag, such as `v0.1.0`, on `main`. Once it has one, `make check` fails when the library
changes and its version line does not.

## Licence

[zlib](LICENSE), as ludo has.
