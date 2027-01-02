# nekomata, in ludo

A library with what a game needs around its rules, written in
[ludo](https://github.com/ludo-lang/ludo): a screen of the game's own pixels, screen shake and flashes,
sprites by number, players and their devices, prompts that show the right key, a pause menu, saves, and a
palette that code and sprites follow.

Beside it is `anim`, a library of its own that plays animations.

With them comes a tools window, also written in ludo, which changes a game's palette and its animations while
the game runs.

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

To play animations, copy [`libs/anim`](libs/anim) too, or alone: it uses no other library.
[`anim.ludo`](libs/anim/anim.ludo) says how an animation file looks and how a game plays it.
[`examples/animation`](examples/animation/animation.ludo) is a cat that idles, walks and bonks, a port of
nekomata's example. Play it with

```sh
ludo examples/animation/animation.ludo
```

and change its `animations/cat.ludo` meanwhile, by hand or with the tools:

```sh
ludo tool tools.ludo examples/animation/
```

## Change a game's palette

Clone this repository, and give the tools the folder that has your game's `palette.ludo`:

```sh
ludo tool tools.ludo my_game/
```

The tab *Palette* shows each colour with its name. Click one and turn its dials, or type its hex value. Each
change is saved at once, and on Linux a game that runs beside the tools takes it on, in its code and in its
sprites alike. The PNGs are never written. A game without a `palette.ludo` gets a first palette from their
colours.

![The Palette tab on Rooftops, with its dark blue changed to green](docs/palette-tab.png)

[The Palette tab](docs/palette-tab.md) describes all of it: colour ramps, greyscale, the preview of a sprite, adding
and renaming colours, and your text editor at the same time.

## Make a game's animations

The tab *Animation* of the same window makes animations from the cells of your sprite sheet. All those of a file play
side by side, as the game plays them, and each of their frames is a block: drag its edge for another time, drag it to
another place, or give it an event such as a footstep. Each change is saved at once, and a game that runs beside the
tools goes on with it.

![The Animation tab on the cat of examples/animation](docs/animation-tab.png)

[The Animation tab](docs/animation-tab.md) describes all of it: the mouse and the keys, animation files, names, and
your text editor at the same time.

## Work on it

`make check` runs the tests on Linux on x86-64, interpreted and compiled. It needs git, make and a C
compiler that has ASan, such as gcc. The first run fetches ludo, at the commit that
[`LUDO_COMMIT`](LUDO_COMMIT) names, into `.deps/ludo`.

`make tools-test` plays the tools' tests alone, and `make tools-test TEST=play_tools_NAME` those of
`tests/test_tools_NAME.c`.

`make window-check` recolours Rooftops, ludo's example, and changes the walk of the cat in `examples/animation`,
from the tools while they run, all in real windows. It finishes within two minutes once ludo is built with its
window. For that it needs CMake and some headers, which
`.deps/ludo/tools/build-sdl3.sh --packages` lists for Debian and Ubuntu, and besides them
`xvfb libxtst6 mesa-vulkan-drivers`.

`make format` formats the C files of the tests. It needs [uv](https://docs.astral.sh/uv/).

### The libraries and ludo at the same time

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

The example here has copies as well. `make copies` brings them up to date, and `make check` fails when they
are not.

### Versions

Each library has a version of its own. A version is a tag on `main`: `v0.1.0` is one of `nekomata`, and
`anim-v0.1.0` one of `anim`. Once it has one, `make check` fails when that library changes and its version
line does not.

## Licence

[zlib](LICENSE), as ludo has.
