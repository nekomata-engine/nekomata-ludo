# The Animation tab

The **tools window** works on the files of one game. Its tab *Animation* shows the game's **animation files**: those
right in `animations/`, each with the animations of one character or object. It plays them as the game does, by the
same functions of the library `anim`. It cannot change a file yet.

- [Start](#start)
- [Mouse and keys](#mouse-and-keys)
- [What plays](#what-plays)
- [The rows](#the-rows)
- [The sprites](#the-sprites)
- [Your text editor at the same time](#your-text-editor-at-the-same-time)
- [A file that is read-only](#a-file-that-is-read-only)

## Start

```sh
ludo tool tools.ludo my_game/
```

1. Click the tab *Animation*. The first file is open. Click another at the left to open it.
2. Each animation of the file plays at the top, with its name.
3. Click a row, or press Up and Down, to select an animation.

[`examples/animation`](../examples/animation/animation.ludo) in this repository has a cat to try it with. The form of
a file is in [`anim.ludo`](../libs/anim/anim.ludo). The game needs the library `anim` in `libs/`. Without it the tab
works, and says in red that the files will not compile.

## Mouse and keys

| Mouse or key | What it does |
|---|---|
| Click a file, or Page Up and Page Down | Opens it |
| Wheel over the files | Goes to more of them |
| Click a row, or Up and Down | Selects an animation |
| P | Play and pause |
| Home | Starts all animations again |
| Wheel over the text | Scrolls it |

## What plays

All animations of a file start at the same time and run on one clock. The first six are at the top. A loop starts
over, and a `once` stays on its last frame until you press *Restart*. When an **animation event** happens, its name shows below
the animation for a moment.

The speed goes from a quarter to twice the game's. Below it is how far the selected animation is into its round.

## The rows

Each animation has a row, and each of its animation frames a block, as wide as its time. In it are the sprite, its
number in the sheet, and the milliseconds where there is room. A flag above a block is its event. The block that is
shown has a blue edge, and the red line is the time. A very short block is drawn wider than its time, so that you can
see it.

Five rows are shown. Up and Down go to the others. What is longer than the ruler is cut at its end.

## The sprites

They are those of the game's `sprites.png`, in the colours that the [Palette tab](palette-tab.md) has open, also where
they are not saved. A cell is as large as the one chosen there, below the preview. A sprite that the sheet does not
have is left empty.

## Your text editor at the same time

A change to the file or to `sprites.png` shows within a second. What plays goes on, and the selected animation stays
selected. When the open file is deleted, the one beside it opens.

## A file that is read-only

The tools will write these files whole, so they take only what they understand: the two lists in the form above,
with any spacing and with comments, and the constants of the animations and events. Anything else makes the file
**read-only**. The tab shows the reason with its line, and the text, and never writes the file.

- Names have small letters, digits and `_`, with 40 letters at most.
- The animation frames are in the order of the animations. None is used twice, and none is left over.
- A file has up to 64 animations and 1024 animation frames.
