# The Animation tab

The **tools window** works on the files of one game. Its tab *Animation* shows the game's **animation files**: those
right in `animations/`, each with the animations of one character or object. It plays them as the game does, by the
same functions of the library `anim`. You make animations from the cells of your sprite sheet, and whole files too, and
each change is saved at once, so that the running game takes it on.

![The Animation tab on the cat of examples/animation: what plays, the rows with their blocks, the sheet and the file's text](animation-tab.png)

- [Start](#start)
- [Mouse and keys](#mouse-and-keys)
- [What plays](#what-plays)
- [The rows](#the-rows)
- [Changing a block](#changing-a-block)
- [Animation files](#animation-files)
- [Changing an animation](#changing-an-animation)
- [Names](#names)
- [Saving and undo](#saving-and-undo)
- [The sprite sheet](#the-sprite-sheet)
- [Your text editor at the same time](#your-text-editor-at-the-same-time)
- [A file that is read-only](#a-file-that-is-read-only)

## Start

Give the tools the folder of your game, and start the game beside them, in another terminal:

```sh
ludo tool tools.ludo my_game/
ludo my_game/my_game.ludo
```

1. Click the tab *Animation*. The first file is open. Click another at the left to open it. Without one, press
   *New file*.
2. Each animation of the file plays at the top, with its name.
3. Click a row, or press Up and Down, to select an animation.
4. Click cells of the sprite sheet at the bottom. Each adds an animation frame.

The game has each change within a second, and goes on with the animation that it was playing. That is so on Linux. On
Windows the tools are **untested**, and a game there shows the changes when it is started again.

[`examples/animation`](../examples/animation/animation.ludo) in this repository has a cat to try it with. The form of
a file is in [`anim.ludo`](../libs/anim/anim.ludo). The game needs the library `anim` in `libs/`. Without it the tab
works, and says in red that the files will not compile.

## Mouse and keys

| Mouse or key | What it does |
|---|---|
| Click a file, or Page Up and Page Down | Opens it |
| Wheel over the files | Goes to more of them |
| Click *New file*, *Rename* or *Delete* | Makes a file, renames the open one or deletes it |
| Click a row, or Up and Down | Selects an animation. Down on the last one brings *+ Add* into view |
| Click a block | Selects it. A click beside the blocks selects none |
| Drag the right edge of a block | Changes its time in steps of 10 ms, and with Shift of 1 ms |
| Drag a block onto another | Moves it there |
| Double click a block or its flag | Opens the name of its animation event |
| Delete or Backspace | Deletes the selected block |
| Wheel over the rows or the ruler | Zooms the time axis |
| Shift and the wheel there | Scrolls the time axis |
| Click `loop` or `once` in a row | Switches between the two |
| Click `ren`, `dup` or `del` in a row | Renames, duplicates or deletes the animation |
| Click *+ Add* after the last row | Adds an animation |
| Click *Reverse* | Turns the order of the selected animation's animation frames round |
| Click `6`, `8`, `12` or `24`, and then *Even out* | Gives each of them the same time, at so many in a second |
| Enter, while a name is typed | Takes the name |
| Escape, or a click elsewhere | Leaves the name as it was |
| Left, Right, Home and End, or a click in the name | Puts the caret elsewhere in it. At first all of it is selected, and typing replaces it |
| Control+Z, or *Undo* | Takes back the last change |
| Click a cell of the sheet | Adds it as an animation frame after the selected block, or at the end |
| Drag across cells of the sheet | Adds them all, in the order of the drag |
| P, or *Pause* and *Play* | Stops all animations where they are, and lets them go on |
| Home, or *Restart* | Starts all animations again |
| Click `0.25x`, `0.5x`, `1x` or `2x` | Chooses how fast they play |
| Wheel over the text | Scrolls it |
| Wheel over the sheet | Zooms it, and keeps the pixel under the mouse in place |
| Q and E | Zoom the sheet out and in, from 0.5 to 20 times |
| W, A, S and D | Move over the sheet |
| Drag on the sheet with the middle button, or with Space held | Moves the sheet |
| 0 | Shows the sheet as at the start |
| R | Shows or hides the grid and the numbers |
| B | Changes what is behind the sheet: grey, black or white |

## What plays

All animations of a file start at the same time and run on one clock. The first six are at the top. A loop starts over,
and a `once` stays on its last animation frame until you press *Restart*. When an **animation event** happens, its name
shows below the animation for a moment.

The speed goes from a quarter to twice the game's. Below it is how far the selected animation is into its round.

## The rows

Each animation has a row, and each of its animation frames a block, as wide as its time. In it are the sprite, its
number in the sheet, and the milliseconds where there is room. A flag above a block is its animation event. The block
that is shown has a blue edge, and the red line is the time. A very short block is drawn wider than its time, so that
you can see it.

Five rows are shown, and after the last animation is one with *+ Add*. Up and Down go to the others. A block that you
select is yellow. What is longer than the ruler is cut at its end.

The wheel away from you makes all blocks wider, and the time under the pointer stays where it is. With Shift it goes to
earlier times, and towards you to later ones. At the left end of the ruler a picture or a number that is not wholly in
the row is left out. Where two flags are close, the name of the first ends at the second.

## Changing a block

- **Time.** Drag the right edge of a block. It lights up in blue where a press takes it. The time goes in steps of
  10 ms, or of 1 ms while you hold Shift, and is 1 ms at least. The blocks after it move along.
- **Place.** Drag a block onto another of its animation. It takes that place, and those between move up. Let go after
  the last block to put it at the end.
- **Animation event.** Double click a block, type the name and press Enter. Escape, or a click elsewhere, leaves it as
  it was. An empty name takes the animation event away. Several blocks can have the same one.
- **Delete** takes the selected block away. The next one is selected then.

A whole drag is one step of undo, and is saved when you let go.

## Animation files

The list at the left has the files right in `animations/`, 64 at most. The buttons below it are for files:

- ***New file*** makes `anim_1`, or the next number that is free, with one animation `idle` that has no animation frames
  yet. The file opens, and so does its name: type another and press Enter, or press Escape to keep it.
- ***Rename*** opens the name of the open file. Enter renames it, and Escape leaves the name as it was. Undo still
  takes back what you did before. Your game's code is not changed: it has the old name in
  `use "./animations/cat.ludo"` and in `cat.WALK`, and its compile errors name the places. A message reminds you.
- ***Delete*** asks with *Delete?*, and a second click within three seconds deletes the open file. There is no undo
  for it. The file that comes next in the list opens.

A file's name is a name in your game's code, so it has the letters a to z and A to Z, digits and `_`, begins with no
digit, has 40 letters at most, and is no word of ludo's own. `anim` is the library's. A name that another file has is
refused, also where only capitals differ, because Windows and macOS take the two for one. A file that has another kind
of name can be opened and renamed all the same.

A file that is read-only can be renamed and deleted too. Where the disk refuses a new file, a name or a deletion, a
message says so, and all stays as it was. When another program changed the file just before, you see that change, and
the file is neither renamed nor deleted.

## Changing an animation

- ***+ Add***, after the last row, adds an animation at the end. Type its name and press Enter.
- **`loop` and `once`** say what it does after its last animation frame: it starts over, or it stays.
- **`ren`** opens its name. Enter takes what you typed, and Escape leaves the name as it was.
- **`dup`** puts a copy after it, with its animation frames and their animation events. The copy of `walk` is
  `walk_copy`, and the next one `walk_copy_2`. Its name opens at once: type another, or press Escape to keep it.
- **`del`** deletes it. A file keeps one animation at least.
- ***Reverse*** puts the animation frames of the selected animation in the other order. An animation event stays with
  its animation frame.
- ***Even out*** gives each animation frame of the selected animation the same time. Choose first how many there are in
  a second: 6, 8, 12 or 24. At 8 each lasts 125 ms.

## Names

An animation's name is its constant in the file, in capitals: `walk` is `cat.WALK` in the game. An animation event has
`_EVENT` after it: `step` is `cat.STEP_EVENT`. The tab writes these constants. A name that cannot be is refused while
you type, with the reason beside it:

- It has small letters, digits and `_`, begins with no digit, and has 40 letters at most.
- No other animation of the file has it.
- It would not have the constant of an animation event: with one that is `step` there can be no animation `step_event`.
- `animations` and `frames` are the names of the two lists, and no animation can have them.

An animation event's name follows the same rules, but several animation frames can have it, and `frames` is no trouble.
With an animation `step_event` there can be no animation event `step`.

The tab never changes your game's code. After you rename or delete an animation that the game uses, its compile errors
in the terminal name the places.

## Saving and undo

Each finished change is one step of undo, and is saved at once. Undo is saved too. The tab keeps 64 steps, and begins
anew when you open another file or when another program changes this one.

When a file cannot be written, *not saved* shows in red at the top. The next change writes the whole file, and so that
one too. Before another file opens, the tab tries again. If that fails too, this file stays open with your changes, and
a message says so.

## The sprite sheet

At the bottom left is the game's `sprites.png`, cut into cells that are numbered from 1, as your game counts its
sprites. It has the colours that the [Palette tab](palette-tab.md) has open, also where they are not saved.

- **A click on a cell** adds it to the selected animation: after the selected block, or at the end where none is
  selected. The new block is selected then, so the next click goes after it.
- **A drag across cells** adds all of them: row by row, in the direction of the drag. From right to left they come in
  that order. It is one step of undo. You can let go outside the sheet.
- A new block lasts as long as the last one of its row, or 100 ms in an empty row.
- The cells of the selected animation have a yellow edge and their places in it: `1,3` is shown first and third.
- The cells' own numbers are hidden while a cell is too small for them.

**How large a cell is** you choose in the Palette tab, below the preview. Both tabs have the same size, and it is
remembered for the next time.

When your paint program saves another `sprites.png`, it shows within a second, at the same zoom and place. It can have
fewer cells than an animation uses. The sheet then says in red which sprite is missing, its block has no picture, and
the file stays as it is. Press 0 where you see no sheet.

## Your text editor at the same time

A change to the file or to `sprites.png` shows within a second. What plays goes on, and the selected animation stays
selected. The file on the disk always wins: a name that you are typing, a drag, or a change that could not be saved,
is dropped then, and a message says so. When the open file is deleted, the one beside it opens.

## A file that is read-only

The tools write these files whole, so they take only what they understand: the two lists in the form above, with any
spacing and with comments, which are lost when the tab writes the file, and the constants of the animations and
animation events. Anything else makes the file **read-only**. The tab shows the reason with its line, and the text, and
never writes the file.

- Names have small letters, digits and `_`, with 40 letters at most.
- The animation frames are in the order of the animations. None is used twice, and none is left over.
- A file has up to 64 animations, 1024 animation frames and 64 different animation events.
