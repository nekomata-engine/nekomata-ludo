/* Plays the tools window over a folder in memory, interpreted and compiled, for the programs
   test_tools*.c. Each of them is a program of its own, and `make check` runs them all. Its words:

   - a script of hands, one after the other: POINT, CLICK, KEYS, TYPE, WAIT,
     DRAG, WHEEL;
   - what the folder has: file_change, with ROOFTOPS and THE_LIBRARY, or CAT and THE_ANIM_LIBRARY;
   - what is drawn: filled, outlined, line_drawn, written, and in_frame for when;
   - what the Animation tab shows: INTRO, OPEN_IS and LISTED, and CAT_PLAYS for a play of the cat;
   - what a place on the canvas shows at the end, sprites too: pixel_at;
   - what the folder has at the end: left_behind. */
#ifndef NEKOMATA_TOOLS_PLAY_H
#define NEKOMATA_TOOLS_PLAY_H

#include "compare.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define COUNT(a) (sizeof(a) / sizeof(a)[0])

/* ---- Colours ------------------------------------------------------------------------ */

/* The tools' own, as tools/window/theme.ludo has them. */
enum {
    BACK = 0x1e1e1e,
    SURFACE = 0x2a2a2a,
    SURFACE_HIGH = 0x333333,
    BORDER = 0x444444,
    TEXT = 0xd4d4d4,
    DIM = 0xbcbcbc,
    MUTED = 0x9c9c9c,
    DANGER = 0xe06c6c,
    ACCENT = 0x569cd6,
    SELECTION = 0xe0c060
};
/* Rooftops' in its PNG, and one that it does not have. */
enum { DARK_BLUE = 0x1d2b53, RED = 0xff004d, PINK = 0xff77a8, PEACH = 0xffccaa, ORANGE = 0xf0a050 };

/* ---- A program of tests --------------------------------------------------------------- */

/* Takes the folder that `make check` filled. Otherwise it says how to start, and is false. */
bool tools_begin(int argc, char **argv);

/* ---- Hands -------------------------------------------------------------------------- */

/* Nothing carries over from one entry to the next: an entry that does not say where the pointer is
   has it outside the window. The button is up between two clicks. */
#define POINT(x, y)                                                                                \
    {                                                                                              \
        .frames = 1, .pointer = {.position = {(x), (y)}, .over = true }                            \
    }
#define PRESS(x, y)                                                                                \
    {                                                                                              \
        .frames = 1, .pointer = {                                                                  \
            .position = {(x), (y)},                                                                \
            .over = true,                                                                          \
            .down = 1u << LUDO_POINTER_LEFT                                                        \
        }                                                                                          \
    }
/* Two entries, and two frames: the press and the release. */
#define CLICK(x, y) PRESS(x, y), POINT(x, y)
/* The same, with keys held at the press. */
#define CLICK_WITH(list, x, y)                                                                     \
    {.frames = 1,                                                                                  \
     .keys = (list),                                                                               \
     .key_count = COUNT(list),                                                                     \
     .pointer = {AT(x, y), .down = 1u << LUDO_POINTER_LEFT}},                                      \
        POINT(x, y)
/* `list` is an array of ludo_key, held together for a frame and then let go. */
#define KEYS(list) {.frames = 1, .keys = (list), .key_count = COUNT(list)}, WAIT(1)
#define TYPE(words) {.frames = 1, .text = (words)}
#define WAIT(n) {.frames = (n)}

/* The mouse beyond a click. */
#define AT(x, y) .position = {(x), (y)}, .over = true
/* A frame of a drag: the mouse goes up by so many pixels while the pointer stays, as it does when
   the window keeps it. */
#define DRAG(x, y, up)                                                                             \
    {                                                                                              \
        .frames = 1, .pointer = {                                                                  \
            AT(x, y),                                                                              \
            .motion = {0, -(float)(up)},                                                           \
            .down = 1u << LUDO_POINTER_LEFT,                                                       \
            .locked = true                                                                         \
        }                                                                                          \
    }
#define DRAG_WITH(list, x, y, up)                                                                  \
    {                                                                                              \
        .frames = 1, .keys = (list), .key_count = COUNT(list), .pointer = {                        \
            AT(x, y),                                                                              \
            .motion = {0, -(float)(up)},                                                           \
            .down = 1u << LUDO_POINTER_LEFT,                                                       \
            .locked = true                                                                         \
        }                                                                                          \
    }
#define LET_GO(x, y)                                                                               \
    {                                                                                              \
        .frames = 1, .pointer = { AT(x, y), .locked = true }                                       \
    }
#define WHEEL(x, y, away)                                                                          \
    {                                                                                              \
        .frames = 1, .pointer = { AT(x, y), .scroll = {0, -(float)(away)} }                        \
    }
#define WHEEL_WITH(list, x, y, away)                                                               \
    {                                                                                              \
        .frames = 1, .keys = (list), .key_count = COUNT(list), .pointer = {                        \
            AT(x, y),                                                                              \
            .scroll = {0, -(float)(away)}                                                          \
        }                                                                                          \
    }
#define RIGHT_CLICK(x, y)                                                                          \
    {.frames = 1, .pointer = {AT(x, y), .down = 1u << LUDO_POINTER_RIGHT}}, POINT(x, y)

/* A hand at a place that has one name, such as `#define HEX 960, 310`. */
#define ON(hand, ...) hand(__VA_ARGS__)

extern const ludo_key enter[1];
extern const ludo_key undo[2];

/* On the tab: Rooftops' second swatch, and the hex value of the palette slot that is selected. */
#define SELECT_DARK_BLUE CLICK(200, 200)
#define OPEN_HEX CLICK(960, 310)
/* Eight frames. The sixth has Enter. */
#define SET_DARK_BLUE(words) SELECT_DARK_BLUE, OPEN_HEX, TYPE(words), KEYS(enter), WAIT(1)

/* The second tab. It shows in the second of its two frames, which is the first in which the
   animations play. */
#define OPEN_ANIMATION CLICK(200, 40)

/* ---- The folder ----------------------------------------------------------------------- */

/* The palette.ludo of ludo's example Rooftops, as it is there. */
const char *rooftops(void);

#define ROOFTOPS {.path = "palette.ludo", .text = rooftops()}
#define THE_LIBRARY {.path = "libs/nekomata/nekomata.ludo", .text = "library nekomata\n"}

/* Its text with one part of it changed. */
const char *rooftops_with(const char *from, const char *to);

/* Rooftops' palette.ludo with another dark blue, as another program saves it. */
#define EDITED rooftops_with("colour = 0x1d2b53", "colour = 0x00aa55")

/* The animation file of the cat in examples/animation: idle, walk and bonk. */
const char *cat(void);
const char *cat_with(const char *from, const char *to);

#define CAT {.path = "animations/cat.ludo", .text = cat()}
#define THE_ANIM_LIBRARY {.path = "libs/anim/anim.ludo", .text = "library anim\n"}

#define PNG(name, rows) {.path = (name), .text = (rows)}
/* For the cat's animations, which show the first two. */
#define SPRITES PNG("sprites.png", FOUR_SPRITES)

/* The text of a file that the tools take for a PNG: PICTURE and then a line for each row of pixels,
   with a letter for each pixel. Any other text is a damaged PNG.

   b, r, p, h   Rooftops' dark blue, red, pink and peach ("skin")
   x            a green that Rooftops has in no slot
   R            its red, half see-through
   .            see-through, and s too, whose colour is its red */
#define PICTURE "picture\n"

/* SHADES "300" has 300 colours in as many columns and rows: shade n, which is 0x400000 + n, is in n
   + 1 pixels, and the rest is see-through. */
#define SHADES "shades "

/* "all unlike" is 60 by 60 pixels, no two of one colour: from 0x800000 on. */
#define ALL_UNLIKE "all unlike"

/* The sheet of Rooftops, as it is there: two cells of 16 by 16, which are its cat. */
#define ROOFTOPS_CAT                                                                               \
    PICTURE "b.....b..b....b.b.....b..b....b.\n"                                                   \
            "bb...bb.bhb..bhbbb...bb.bhb..bhb\n"                                                   \
            "brbbbrb.bhb..bhbbrbbbrb.bhb..bhb\n"                                                   \
            "bhhhhhb.bhb..bhbbhhhhhb.bhb..bhb\n"                                                   \
            "bhbhbhb..bhb.bhbbbbhbbb..bhb.bhb\n"                                                   \
            "bhhphhb..bhhbhb.bhhphhb..bhhbhb.\n"                                                   \
            "bhhhhhb...bhhb..bhhbhhb...bhhb..\n"                                                   \
            "bhhhhhb...bhb...bhhhhhb...bhb...\n"                                                   \
            ".bhhhb....bhb....bhhhb....bhb...\n"                                                   \
            ".bhhhhb...bhb....bhhhhb...bhb...\n"                                                   \
            ".bhhhhhb.bhb.....bhhhhhb.bhb....\n"                                                   \
            "bhhhhhhhbhhb....bhhhhhhhbhhb....\n"                                                   \
            "bhhhbhhhhhb.....bhhhbhhhhhb.....\n"                                                   \
            "bhhhbhhhhb......bhhhbhhhhb......\n"                                                   \
            "bhhhbhhhhb......bhhhbhhhhb......\n"                                                   \
            ".bbbbbbbb........bbbbbbbb.......\n"

/* Four cells of 16 by 16, each of one colour: dark blue, peach, red and pink. */
#define FOUR_ROW "bbbbbbbbbbbbbbbbhhhhhhhhhhhhhhhhrrrrrrrrrrrrrrrrpppppppppppppppp\n"
#define FOUR_ROWS FOUR_ROW FOUR_ROW FOUR_ROW FOUR_ROW
#define FOUR_SPRITES PICTURE FOUR_ROWS FOUR_ROWS FOUR_ROWS FOUR_ROWS

/* Of the play before, in each of its two runs the same. */
typedef struct left {
    bool has_palette;
    char palette[65536];   /* palette.ludo as it is at the end */
    size_t writes;         /* how often the tools wrote a file, or tried to */
    char animation[65536]; /* the animation file that was written last, whichever it was, or "" */
} left;
extern left left_behind;

/* From this frame on, where it is not 0, a file is there and has a version, but cannot be read, as
   one of another user. file_change.failing makes every call fail. */
extern unsigned reads_fail_from;

/* ---- Playing ------------------------------------------------------------------------- */

/* A play of hands over a folder, for `plays` or `never_does`. */
play tab_play(const held *script, size_t script_count, unsigned frames, const file_change *folder,
              size_t files, const char *const *shows, size_t show_count);

/* Plays tools.ludo. False, with the reason on stderr, when the runs differ or did not go as `how`
   says. */
bool plays(const play *how);

/* Both in one. */
bool tab_plays(const held *script, size_t script_count, unsigned frames, const file_change *folder,
               size_t files, const char *const *shows, size_t show_count);

/* Plays over the cat with its library and SPRITES, and the animation file is this at the end, after
   so many writes. */
bool cat_leaves(const held *script, size_t script_count, unsigned frames, const char *const *shows,
                size_t show_count, const char *file, size_t writes);
#define CAT_PLAYS(script, frames, shows, file, writes)                                             \
    LUDO_CHECK(cat_leaves(script, COUNT(script), frames, shows, COUNT(shows), file, writes))

/* The same for a program of tests/, by its file's name. */
bool plays_file(const char *file, const play *how);

/* Whether the file plays as `how` says and nothing that it does has `part` in it. */
bool never_does(const char *file, play how, const char *part);

/* Whether `ludo check` takes this text as the palette.ludo of a game that has the library. It
   prints what is wrong. */
bool is_taken_by_ludo(const char *text);

/* `ludo check` takes each animation file that a play writes, in a game that has the library. It is
   asked as the file is written, and the program ends where it does not. */

/* ---- What is drawn ----------------------------------------------------------------- */

/* Each gives the beginning of a line of the record (compare.h), for play.shows. Places are the
   canvas's pixels and colours are 0xrrggbb. The text stays for the next 250 calls. */
const char *filled(float x, float y, float w, float h, uint32_t colour);
/* The outline's outer edge is the box. */
const char *outlined(float x, float y, float w, float h, float thickness, uint32_t colour);
const char *line_drawn(float ax, float ay, float bx, float by, float thickness, uint32_t colour);
/* By the top left corner of its first letter. */
const char *written(const char *text, float x, float y, float size, uint32_t colour);

/* One of these, but so much of it shows, of 255. */
const char *see_through(const char *what, unsigned alpha);

/* Any of these in the picture of the sprite sheet, whose left top corner is (0, 0). */
const char *in_drawer(const char *what);

/* Any of these, or another beginning of a line, in one frame only; the first is 1. */
const char *in_frame(unsigned frame, const char *what);

/* Rooftops' second swatch. */
#define DARK_BLUE_IS(colour) filled(175, 136, 122, 150, (colour))

/* In the Animation tab: the line at its top, and what else can be there. */
#define INTRO(words) written(words, 30, 99, 16, DIM)
#define NOT_SAVED written("not saved", 890, 99, 16, DANGER)
/* The names in its list of files, from 0. */
#define OPEN_IS(name, i) written(name, 40, 134 + 24 * (float)(i), 16, TEXT)
#define LISTED(name, i) written(name, 40, 134 + 24 * (float)(i), 16, DIM)
/* Its button, which is TEXT where there is something to undo, and MUTED where not. */
#define UNDO_IS(colour) written("Undo", 750, 135, 16, colour)

/* A message's first line and its second. */
#define SAID(words) written(words, 850, 654, 8, TEXT)
#define SAID_BELOW(words) written(words, 850, 666, 8, TEXT)

/* What the last frame of the play before has at this pixel, as 0xrrggbb: of boxes that are filled
   and of the sprites of images that the tools made or drew into. Lines and letters are not in it.
 */
uint32_t pixel_at(float x, float y);

#endif
