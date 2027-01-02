/* The tools window: what the Palette tab shows of a game's folder, and its controls. What can be
   changed there has a program of its own for each part, test_tools_*.c. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

static void check_the_palettes_file_is_read_and_written(void) {
    static const char *const shows[] = {
        "line='the palette's file is read and written as it should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("palette_file.ludo", &how));
}

/* ---- The Palette tab ------------------------------------------------------------------ */

enum {
    BACK = 0x1e1e1e,
    SURFACE = 0x2a2a2a,
    BORDER = 0x444444,
    TEXT = 0xd4d4d4,
    DIM = 0xbcbcbc,
    MUTED = 0x9c9c9c,
    DANGER = 0xe06c6c,
    ACCENT = 0x569cd6,
    SELECTION = 0xe0c060
};

/* Rooftops' ten slots are four to a row. Each has its colour, its name below, and at its right the
   painted colour, or a stroke where there is none. */
static void check_every_slot_has_a_swatch(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    const char *const shows[] = {
        written("10 slots in palette.ludo", 30, 99, 16, DIM),
        filled(42, 136, 121, 150, 0x000000),
        written("black", 42, 290, 8, DIM),
        filled(133, 136, 30, 150, SURFACE),
        line_drawn(133, 286, 163, 136, 1, MUTED),
        filled(175, 136, 122, 150, 0x1d2b53),
        written("dark_blue", 175, 290, 8, DIM),
        filled(267, 136, 30, 150, 0x1d2b53),
        filled(309, 136, 121, 150, 0x7e2553),
        written("dark_purple", 309, 290, 8, DIM),
        filled(442, 136, 122, 150, 0xfff1e8),
        written("white", 442, 290, 8, DIM),
        filled(42, 312, 121, 151, 0xff004d),
        written("red", 42, 467, 8, DIM),
        filled(133, 312, 30, 151, 0xff004d),
        filled(175, 312, 122, 151, 0xffa300),
        written("orange", 175, 467, 8, DIM),
        filled(309, 312, 121, 151, 0xffec27),
        written("yellow", 309, 467, 8, DIM),
        filled(442, 312, 122, 151, 0x83769c),
        written("indigo", 442, 467, 8, DIM),
        filled(42, 489, 121, 151, 0xff77a8),
        written("pink", 42, 644, 8, DIM),
        filled(133, 489, 30, 151, 0xff77a8),
        filled(175, 489, 122, 151, 0xffccaa),
        written("peach", 175, 644, 8, DIM),
        filled(267, 489, 30, 151, 0xffccaa),
    };
    const play how = {.frames = 2,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(never_does("tools.ludo", how, "text='palette.ludo will not compile"));
}

/* The first slot is selected at first. A press anywhere in a cell selects, and one between the
   swatches and the column does nothing. Being over one marks it, and no more. */
static void check_a_click_selects(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {WAIT(1), CLICK(300, 480), CLICK(171, 131), CLICK(580, 200),
                                  POINT(60, 200)};
    const char *const shows[] = {
        in_frame(1, outlined(42, 136, 121, 150, 3, SELECTION)),
        in_frame(1, written("slot 1 of 10", 890, 126, 16, TEXT)),
        in_frame(1, written("000000", 958, 305, 16, TEXT)),
        in_frame(1, written("not painted", 1080, 258, 8, DIM)),
        in_frame(1, line_drawn(1080, 254, 1250, 164, 1, MUTED)),
        in_frame(2, outlined(175, 312, 122, 151, 3, SELECTION)),
        in_frame(2, outlined(42, 136, 121, 150, 1, BORDER)),
        in_frame(2, written("slot 6 of 10", 890, 126, 16, TEXT)),
        in_frame(2, written("orange", 890, 150, 8, TEXT)),
        in_frame(2, filled(890, 164, 170, 90, 0xffa300)),
        in_frame(2, written("ffa300", 958, 305, 16, TEXT)),
        in_frame(4, written("slot 2 of 10", 890, 126, 16, TEXT)),
        in_frame(4, filled(1080, 164, 170, 90, 0x1d2b53)),
        in_frame(4, written("painted", 1080, 258, 8, DIM)),
        in_frame(7, written("slot 2 of 10", 890, 126, 16, TEXT)),
        in_frame(8, outlined(42, 136, 121, 150, 3, ACCENT)),
        in_frame(8, written("slot 2 of 10", 890, 126, 16, TEXT)),
    };
    const play how = {.frames = 8,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
}

/* ---- Files that are not as the tools write them ----------------------------------------- */

#define ONE_SLOT                                                                                   \
    "use \"nekomata\"\npub const SLOTS: [1]nekomata.PaletteSlot = {\n"                             \
    "  { name = \"sky\", colour = 0x123456 },\n}\n"

/* ludo takes what these tests take for a game's palette. */
static void check_the_palettes_here_are_ludos(void) {
    LUDO_CHECK(is_taken_by_ludo(rooftops()));
    LUDO_CHECK(is_taken_by_ludo(ONE_SLOT));
}

/* Clicks and keys all over it leave the file as it is. What could be read is shown. */
static void check_what_is_not_understood_is_read_only(void) {
    static const char file[] = ONE_SLOT "const MINE: f32 = 1.0\n";
    static const ludo_key undo[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};
    static const file_change folder[] = {{.path = "palette.ludo", .text = file}, THE_LIBRARY};
    static const held script[] = {WAIT(1),         CLICK(100, 200), CLICK(960, 310), TYPE("ff"),
                                  CLICK(960, 530), KEYS(undo),      WAIT(70)};
    const char *const shows[] = {
        written("palette.ludo is read-only", 30, 99, 16, DANGER),
        written("line 5: only the slots' functions can follow the list", 30, 119, 8, DANGER),
        written("sky", 42, 644, 8, DIM),
    };
    const play how = {.frames = 80,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
    LUDO_CHECK(strcmp(left_behind.palette, file) == 0);
}

static void check_a_file_that_cannot_be_read_is_read_only(void) {
    static const file_change folder[] = {{.path = "palette.ludo", .text = ONE_SLOT},
                                         {.failing = LUDO_FILE_FAILED}};
    const char *const shows[] = {
        written("palette.ludo is read-only", 30, 99, 16, DANGER),
        written("the file could not be read", 30, 119, 8, DANGER),
    };
    const play how = {.frames = 2,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
}

static void check_a_folder_without_a_palette_says_so(void) {
    static const file_change folder[] = {THE_LIBRARY};
    static const held script[] = {WAIT(1), CLICK(100, 200)};
    const char *const shows[] = {written("This folder has no palette.ludo", 30, 99, 16, DIM)};
    const play how = {.frames = 4,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(!left_behind.has_palette && left_behind.writes == 0);
}

static void check_a_game_without_the_library_is_told(void) {
    const file_change folder[] = {ROOFTOPS};
    const char *const shows[] = {
        written("palette.ludo will not compile:", 890, 614, 8, DANGER),
        written("this game has no libs/nekomata.", 890, 628, 8, DANGER),
        written("10 slots in palette.ludo", 30, 99, 16, DIM),
    };
    const play how = {.frames = 1,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
}

/* ---- As many slots and as long names as there can be ------------------------------------- */

/* A palette of `count` slots that are c0, c1 and so on, with their numbers as their colours. */
static const char *palette_of(unsigned count) {
    static char text[32768];
    size_t at = (size_t)snprintf(
        text, sizeof text, "use \"nekomata\"\npub const SLOTS: [%u]nekomata.PaletteSlot = {\n",
        count);
    for (unsigned i = 0; i < count; i++) {
        at += (size_t)snprintf(text + at, sizeof text - at, "{ name = \"c%u\", colour = %u },\n", i,
                               i);
    }
    (void)snprintf(text + at, sizeof text - at, "}\n");
    return text;
}

/* 16 to a row and a column, whose swatches have no name: the last one says its own when it is
   selected, and it is inside the grid, which ends at 570 and 660. */
static void check_256_slots_fit(void) {
    const file_change folder[] = {{.path = "palette.ludo", .text = palette_of(256)}, THE_LIBRARY};
    static const held script[] = {CLICK(569, 659)};
    const char *const shows[] = {
        filled(42, 136, 21, 21, 0),
        filled(542, 632, 22, 22, 255),
        outlined(542, 632, 22, 22, 3, SELECTION),
        written("slot 256 of 256", 890, 126, 16, TEXT),
        written("c255", 890, 150, 8, TEXT),
    };
    const play how = {.frames = 2,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(never_does("tools.ludo", how, "text='c254'"));
}

/* A name has the width of its swatch, 121 or 122 here, and is whole beside them. */
static void check_a_long_name_stays_with_its_swatch(void) {
    static const file_change folder[] = {
        {.path = "palette.ludo",
         .text = "use \"nekomata\"\npub const SLOTS: [2]nekomata.PaletteSlot = {\n"
                 "{ name = \"a_very_long_name_of_forty_letters_indeed\", colour = 1 },\n"
                 "{ name = \"b\", colour = 2 } }\n"},
        THE_LIBRARY};
    const char *const shows[] = {
        written("a_very_long_nam", 42, 644, 8, DIM),
        written("b", 175, 644, 8, DIM),
        written("a_very_long_name_of_forty_letters_indeed", 890, 150, 8, TEXT),
    };
    const play how = {.frames = 1,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
}

/* ---- The window ------------------------------------------------------------------------- */

/* Over two palettes that have nothing in common, and over none. */
static void check_the_windows_colours_are_its_own(void) {
    static const file_change one[] = {{.path = "palette.ludo", .text = ONE_SLOT}, THE_LIBRARY};
    const file_change other[] = {ROOFTOPS, THE_LIBRARY};
    const char *const shows[] = {
        filled(0, 0, 1280, 720, BACK),
        filled(20, 20, 132, 36, ACCENT),
        written("Palette", 30, 30, 16, BACK),
        outlined(20, 70, 1240, 630, 1, BORDER),
        written("Palette editor", 30, 74, 16, TEXT),
    };
    play how = {.frames = 1, .shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    how.changes = one;
    how.change_count = COUNT(one);
    LUDO_CHECK(plays(&how));
    how.changes = other;
    how.change_count = COUNT(other);
    LUDO_CHECK(plays(&how));
}

/* A button fires when it is let go, and only if the press began on it and ended on it. */
static void check_buttons_and_tabs(void) {
    static const held script[] = {
        POINT(299, 135), CLICK(100, 100),                  /* frames 2 and 3 */
        PRESS(300, 110),                                   /* beside it, and then let go on it */
        POINT(299, 110), PRESS(110, 110),                  /* on it, and then let go beside it */
        PRESS(110, 137), POINT(110, 137), CLICK(120, 210), /* the one that is off */
        CLICK(100, 30),                                    /* the second tab, in frame 12 */
        WAIT(2),
    };
    const char *const shows[] = {
        in_frame(1, outlined(100, 100, 200, 36, 1, ACCENT)),
        in_frame(1, filled(100, 100, 200, 36, SURFACE)),
        in_frame(1, written("Go", 184, 110, 16, TEXT)),
        in_frame(1, filled(20, 20, 68, 36, ACCENT)),
        in_frame(1, filled(92, 20, 116, 36, SURFACE)),
        in_frame(2, filled(100, 100, 200, 36, ACCENT)),
        in_frame(2, written("Go", 184, 110, 16, BACK)),
        in_frame(3, "print\tline='go'"),
        in_frame(3, filled(100, 100, 200, 36, SURFACE)),
        in_frame(5, outlined(100, 100, 200, 36, 1, BORDER)),
        in_frame(7, filled(100, 100, 200, 36, SURFACE)),
        in_frame(9, filled(100, 200, 40, 36, SURFACE)),
        in_frame(9, written("To", 104, 210, 16, MUTED)),
        in_frame(12, filled(20, 20, 68, 36, SURFACE)),
        in_frame(12, filled(92, 20, 116, 36, ACCENT)),
        in_frame(12, written("Twenty", 102, 30, 16, BACK)),
    };
    const play how = {.frames = 13,
                      .script = script,
                      .script_count = COUNT(script),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("controls.ludo", &how));
    for (unsigned frame = 1; frame <= 13; frame++) {
        LUDO_CHECK(frame == 3 || never_does("controls.ludo", how, in_frame(frame, "print")));
    }
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_palettes_file_is_read_and_written();
    check_every_slot_has_a_swatch();
    check_a_click_selects();
    check_the_palettes_here_are_ludos();
    check_what_is_not_understood_is_read_only();
    check_a_file_that_cannot_be_read_is_read_only();
    check_a_folder_without_a_palette_says_so();
    check_a_game_without_the_library_is_told();
    check_256_slots_fit();
    check_a_long_name_stays_with_its_swatch();
    check_the_windows_colours_are_its_own();
    check_buttons_and_tabs();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
