/* Plays the tools window over a folder in memory, interpreted and compiled, for the programs
   test_tools*.c. Each of them is a program of its own, and `make check` runs them all. Its words:

   - a script of hands, one after the other: POINT, CLICK, KEYS, TYPE, WAIT;
   - what the folder has: file_change, with ROOFTOPS and THE_LIBRARY;
   - what is drawn: filled, outlined, line_drawn, written, and in_frame for when;
   - what the folder has at the end: left_behind. */
#ifndef NEKOMATA_TOOLS_PLAY_H
#define NEKOMATA_TOOLS_PLAY_H

#include "compare.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define COUNT(a) (sizeof(a) / sizeof(a)[0])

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
/* `list` is an array of ludo_key, held together for a frame and then let go. */
#define KEYS(list) {.frames = 1, .keys = (list), .key_count = COUNT(list)}, WAIT(1)
#define TYPE(words) {.frames = 1, .text = (words)}
#define WAIT(n) {.frames = (n)}

/* ---- The folder ----------------------------------------------------------------------- */

/* The palette.ludo of ludo's example Rooftops, as it is there. */
const char *rooftops(void);

#define ROOFTOPS {.path = "palette.ludo", .text = rooftops()}
#define THE_LIBRARY {.path = "libs/nekomata/nekomata.ludo", .text = "library nekomata\n"}

/* Of the play before, in each of its two runs the same. */
typedef struct left {
    bool has_palette;
    char palette[65536]; /* palette.ludo as it is at the end */
    size_t writes;       /* how often the tools wrote a file, or tried to */
} left;
extern left left_behind;

/* While it is true, a file is there and has a version, but cannot be read, as one of another user.
   file_change.failing makes every call fail. */
extern bool reads_fail;

/* ---- Playing ------------------------------------------------------------------------- */

/* Plays tools.ludo. False, with the reason on stderr, when the runs differ or did not go as `how`
   says. */
bool plays(const play *how);

/* The same for a program of tests/, by its file's name. */
bool plays_file(const char *file, const play *how);

/* Whether the file plays as `how` says and nothing that it does has `part` in it. */
bool never_does(const char *file, play how, const char *part);

/* Whether `ludo check` takes this text as the palette.ludo of a game that has the library. It
   prints what is wrong. */
bool is_taken_by_ludo(const char *text);

/* ---- What is drawn ----------------------------------------------------------------- */

/* Each gives the beginning of a line of the record (compare.h), for play.shows. Places are the
   canvas's pixels and colours are 0xrrggbb. The text stays for the next 250 calls. */
const char *filled(float x, float y, float w, float h, uint32_t colour);
/* The outline's outer edge is the box. */
const char *outlined(float x, float y, float w, float h, float thickness, uint32_t colour);
const char *line_drawn(float ax, float ay, float bx, float by, float thickness, uint32_t colour);
/* By the top left corner of its first letter. */
const char *written(const char *text, float x, float y, float size, uint32_t colour);

/* The same in one frame only; the first is 1. */
const char *in_frame(unsigned frame, const char *what);

#endif
