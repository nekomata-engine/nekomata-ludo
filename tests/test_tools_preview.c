/* The Palette tab's preview: a cell of one of the folder's PNGs as it was painted and with the
   palette, and what becomes of it when the PNGs change. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

enum { GREEN = 0x00aa33 };

/* The middle of a pixel of a cell of 16 by 16, in the picture as painted and in the other. */
#define BEFORE(x, y) 594 + (x) * 8 + 4, 160 + (y) * 8 + 4
#define AFTER(x, y) 738 + (x) * 8 + 4, 160 + (y) * 8 + 4

#define CLICK_ON(place) CLICK(place)

/* The buttons of the preview. */
#define NEXT_SPRITE CLICK(840, 310)
#define LAST_SPRITE CLICK(610, 310)
#define NEXT_PNG CLICK(840, 410)
#define LAST_PNG CLICK(610, 410)
#define LARGER CLICK(840, 450)
#define SMALLER CLICK(610, 450)

/* See-through, half see-through and off the palette, in two cells. */
#define ODD_ROW "s.RxbrphRRssxx..rR.sxxbbbhhhpppRb\n"

/* ---- The two pictures --------------------------------------------------------------------- */

/* The cat's ear is dark blue and its cheek peach. A click on the ear selects dark blue, whose
   colour is then typed: only the second picture follows, and undo brings it back. */
static void check_the_cat_is_shown_before_and_after(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG("art/sprites.png", ROOFTOPS_CAT)};
    static const held script[] = {
        WAIT(1),   CLICK_ON(BEFORE(0, 0)), CLICK(960, 310), TYPE("f0a050"), KEYS(enter), WAIT(1),
        KEYS(undo)};
    const char *const shows[] = {
        written("as painted", 594, 146, 8, DIM),
        written("with the palette", 738, 146, 8, DIM),
        written("sprite 1", 666, 307, 16, TEXT),
        in_frame(2, written("colour 2 of 10", 890, 126, 16, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, 2, 2, folder, COUNT(folder), shows, 3));
    LUDO_CHECK(pixel_at(BEFORE(0, 0)) == DARK_BLUE && pixel_at(AFTER(0, 0)) == DARK_BLUE);
    LUDO_CHECK(tab_plays(script, COUNT(script), 8, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(BEFORE(0, 0)) == DARK_BLUE && pixel_at(AFTER(0, 0)) == ORANGE);
    LUDO_CHECK(pixel_at(BEFORE(1, 3)) == PEACH && pixel_at(AFTER(1, 3)) == PEACH);
    LUDO_CHECK(tab_plays(script, COUNT(script), 12, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(AFTER(0, 0)) == DARK_BLUE);
}

/* Dark blue, red, pink and peach changed, one after the other, in both cells of the cat and in two
   that have each kind of pixel that there is. */
static void check_the_cat_is_as_in_the_game(void) {
    static const file_change folder[] = {
        PNG("art/sprites.png", ROOFTOPS_CAT),
        PNG("art/odd.png", PICTURE ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW
                               ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW ODD_ROW),
    };
    static const char *const shows[] = {"line='32 cells are as they are in the game'"};
    const play how = {.changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("preview.ludo", &how));
}

/* ---- Cells ------------------------------------------------------------------------------- */

/* Four cells of 8 by 8, of which the second and the fourth have something, and below them too
   little for another row. */
#define GAPS                                                                                       \
    PICTURE "........b.......s.......p.......\n" GAPS_ROW GAPS_ROW GAPS_ROW GAPS_ROW GAPS_ROW      \
        GAPS_ROW GAPS_ROW "rrrrrrrr........rrrrrrrr........\n"
#define EMPTY_ROW "........\n"
#define GAPS_ROW "................ssssssss........\n"

/* The corner pixel of a cell of 8 by 8. */
#define CORNER 738 + 8, 160 + 8

static void check_cells_that_draw_nothing_are_skipped(void) {
    static const file_change folder[] = {THE_LIBRARY, PNG("gaps.png", GAPS)};
    static const held script[] = {SMALLER, SMALLER, NEXT_SPRITE, NEXT_SPRITE, LAST_SPRITE};
    const char *const shows[] = {
        in_frame(1, written("This PNG is smaller than a cell.", 594, 160, 8, DIM)),
        in_frame(1, written("cell 16", 674, 447, 16, TEXT)),
        in_frame(4, written("cell 8", 682, 447, 16, TEXT)),
        in_frame(4, written("sprite 2", 666, 307, 16, TEXT)),
        in_frame(6, written("sprite 4", 666, 307, 16, TEXT)),
        in_frame(8, written("sprite 2", 666, 307, 16, TEXT)),
        in_frame(10, written("sprite 4", 666, 307, 16, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 8, folder, COUNT(folder), shows, 6));
    LUDO_CHECK(pixel_at(CORNER) == DARK_BLUE);
    LUDO_CHECK(tab_plays(script, COUNT(script), 10, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(CORNER) == PINK);
}

static void check_a_png_that_draws_nothing_says_so(void) {
    static const file_change folder[] = {THE_LIBRARY, PNG("no.png", PICTURE "....\n....\n")};
    static const held script[] = {SMALLER, SMALLER, NEXT_SPRITE, CLICK_ON(AFTER(1, 1))};
    const char *const shows[] = {written("This PNG is smaller than a cell.", 594, 160, 8, DIM)};
    LUDO_CHECK(tab_plays(script, COUNT(script), 9, folder, COUNT(folder), shows, COUNT(shows)));
    static const file_change clear[] = {
        THE_LIBRARY, PNG("no.png", PICTURE EMPTY_ROW EMPTY_ROW EMPTY_ROW EMPTY_ROW EMPTY_ROW
                                       EMPTY_ROW EMPTY_ROW EMPTY_ROW)};
    const char *const says[] = {in_frame(4, written("This PNG draws nothing.", 594, 160, 8, DIM))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 9, clear, COUNT(clear), says, COUNT(says)));
}

/* Larger cells keep the place on the sheet: the cat's second picture is cell 2 of 16 and cell 3 of
   8, and there is no whole cell at all of 20. The size is there at the next start, for every game.
 */
static void check_the_size_of_a_cell_is_kept(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG("cat.png", ROOFTOPS_CAT)};
    static const held script[] = {NEXT_SPRITE, SMALLER, SMALLER, SMALLER, WAIT(1)};
    const char *const shows[] = {
        in_frame(2, written("sprite 2", 666, 307, 16, TEXT)),
        in_frame(6, written("cell 8", 682, 447, 16, TEXT)),
        in_frame(6, written("sprite 3", 666, 307, 16, TEXT)),
        in_frame(6, filled(594, 440, 40, 30, SURFACE)),
        in_frame(8, written("cell 8", 682, 447, 16, TEXT)),
        in_frame(8, written("-", 606, 447, 16, MUTED)),
        in_frame(9, written("sprite 3", 666, 307, 16, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 9, folder, COUNT(folder), shows, COUNT(shows)));
    /* The start before is not one of this file's, and knows only ludo's own pictures: one of 32 by
       16 that is see-through. */
    static const file_change clear[] = {THE_LIBRARY, PNG("cat.png", "P\x20\x10\x07")};
    const char *const again[] = {in_frame(1, written("cell 8", 682, 447, 16, TEXT))};
    const play next_start = {.frames = 9,
                             .script = script,
                             .script_count = COUNT(script),
                             .changes = clear,
                             .change_count = COUNT(clear),
                             .stored_by = &interpreter,
                             .shows = again,
                             .show_count = COUNT(again)};
    LUDO_CHECK(plays(&next_start));
}

/* The largest cells fill the picture's place, and then + does nothing more. */
static void check_a_large_cell_fits(void) {
    static char sheet[sizeof PICTURE + 128 * 129];
    size_t at = (size_t)snprintf(sheet, sizeof sheet, PICTURE);
    for (size_t i = 0; i < (size_t)128 * 129; i++) {
        sheet[at++] = i % 129 == 128 ? '\n' : 'x';
    }
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG("large.png", sheet)};
    static const held script[] = {LARGER, LARGER, LARGER, LARGER, LARGER,
                                  LARGER, LARGER, LARGER, LARGER};
    const char *const shows[] = {
        in_frame(16, written("cell 128", 666, 447, 16, TEXT)),
        in_frame(18, written("cell 128", 666, 447, 16, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 18, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(594, 160) == DANGER && pixel_at(721, 287) == DANGER);
    LUDO_CHECK(pixel_at(722, 160) == BACK && pixel_at(738, 160) == DANGER);
}

/* ---- Pixels ------------------------------------------------------------------------------ */

/* Its first row has dark blue, off the palette, half see-through red, and two that are see-through.
 */
#define KINDS                                                                                      \
    PICTURE "bxR.s...........\n" EMPTY EMPTY EMPTY EMPTY EMPTY EMPTY EMPTY EMPTY EMPTY EMPTY EMPTY \
        EMPTY EMPTY EMPTY EMPTY
#define EMPTY "................\n"

/* A cross in both pictures, with the colour as it was painted beside it. */
static void check_off_palette_pixels_are_marked(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG("kinds.png", KINDS)};
    LUDO_CHECK(tab_plays(NULL, 0, 1, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(pixel_at(BEFORE(1, 0)) == DANGER && pixel_at(AFTER(1, 0)) == DANGER);
    LUDO_CHECK(pixel_at(594 + 8, 160) == DANGER && pixel_at(594 + 15, 160) == DANGER);
    LUDO_CHECK(pixel_at(594 + 10, 160) == GREEN && pixel_at(738 + 12, 160) == GREEN);
    LUDO_CHECK(pixel_at(BEFORE(0, 0)) == DARK_BLUE);
    /* Half red over a light square, and nothing but the squares where it is see-through. */
    LUDO_CHECK(pixel_at(BEFORE(2, 0)) == 0x95153c);
    LUDO_CHECK(pixel_at(BEFORE(3, 0)) == SURFACE_HIGH && pixel_at(AFTER(4, 0)) == SURFACE);
}

/* On either picture. Off the palette and see-through, the palette slot stays selected that was. */
static void check_a_click_on_a_pixel_selects_its_slot(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG("kinds.png", KINDS)};
    static const held script[] = {WAIT(1),
                                  CLICK_ON(AFTER(0, 0)),
                                  CLICK_ON(BEFORE(1, 0)),
                                  CLICK_ON(BEFORE(2, 0)),
                                  CLICK_ON(AFTER(1, 0)),
                                  CLICK_ON(AFTER(4, 0)),
                                  CLICK_ON(BEFORE(3, 0))};
    const char *const shows[] = {
        in_frame(1, written("colour 1 of 10", 890, 126, 16, TEXT)),
        in_frame(2, written("colour 2 of 10", 890, 126, 16, TEXT)),
        in_frame(4, written("colour 2 of 10", 890, 126, 16, TEXT)),
        in_frame(6, written("colour 5 of 10", 890, 126, 16, TEXT)),
        in_frame(8, written("colour 5 of 10", 890, 126, 16, TEXT)),
        in_frame(10, written("colour 5 of 10", 890, 126, 16, TEXT)),
        in_frame(12, written("colour 5 of 10", 890, 126, 16, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 13, folder, COUNT(folder), shows, COUNT(shows)));
}

/* Nothing can be off a palette that is not there. */
static void check_without_a_palette_nothing_is_marked(void) {
    static const file_change folder[] = {THE_LIBRARY, PNG("kinds.png", KINDS)};
    static const held script[] = {WAIT(1), CLICK_ON(AFTER(0, 0))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 3, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(pixel_at(BEFORE(1, 0)) == GREEN && pixel_at(AFTER(1, 0)) == GREEN);
}

/* ---- The folder's PNGs --------------------------------------------------------------------- */

/* A sheet of one cell, all of one letter. */
#define ONE(row) PICTURE row row row row row row row row row row row row row row row row
#define BLUES ONE("bbbbbbbbbbbbbbbb\n")
#define REDS ONE("rrrrrrrrrrrrrrrr\n")
#define TWO_REDS ONE("rrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrr\n")
#define PINKS ONE("pppppppppppppppp\n")

static const char *png_named(const char *name) {
    return written(name, 730 - (float)strlen(name) * 4, 411, 8, TEXT);
}

/* By their paths, and round the ends. */
static void check_the_arrows_go_to_other_pngs(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  PNG("art/blue.png", BLUES),
                                  PNG("art/notes.txt", REDS),
                                  PNG("libs/nekomata/keys.png", REDS),
                                  PNG("libs.png", PINKS),
                                  PNG("red.PNG", REDS)};
    static const held script[] = {WAIT(2), NEXT_PNG, NEXT_PNG, NEXT_PNG, LAST_PNG};
    const char *const shows[] = {
        in_frame(1, png_named("art/blue.png")), in_frame(4, png_named("libs.png")),
        in_frame(6, png_named("red.PNG")),      in_frame(8, png_named("art/blue.png")),
        in_frame(10, png_named("red.PNG")),
    };
    const play how = {.frames = 11,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(pixel_at(BEFORE(3, 3)) == RED);
    LUDO_CHECK(never_does("tools.ludo", how, "read_file\tfolder=1\tpath='libs/"));
}

/* A damaged one, one that is too large, and then one alone. */
static void check_what_cannot_be_read_is_named_and_skipped(void) {
    const file_change folder[] = {
        ROOFTOPS,          THE_LIBRARY,        PNG("a.png", "nothing"),       PNG("b.png", BLUES),
        PNG("c.png", "L"), PNG("d.png", REDS), {.frame = 20, .path = "a.png"}};
    static const held script[] = {WAIT(4), NEXT_PNG, NEXT_PNG, LAST_PNG, WAIT(60)};
    const char *const shows[] = {
        in_frame(1, written("skipped, as 1 cannot be read:", 594, 473, 8, DANGER)),
        in_frame(1, written("a.png", 594, 482, 8, DANGER)),
        in_frame(4, written("skipped, as 2 cannot be read:", 594, 473, 8, DANGER)),
        in_frame(4, png_named("b.png")),
        in_frame(6, png_named("d.png")),
        in_frame(8, png_named("b.png")),
        in_frame(10, png_named("d.png")),
        in_frame(61, written("c.png", 594, 482, 8, DANGER)),
        in_frame(61, png_named("d.png")),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 64, folder, COUNT(folder), shows, COUNT(shows)));
    static const file_change bad[] = {THE_LIBRARY, PNG("a.png", "nothing")};
    const char *const says[] = {written("None of the PNGs can be used.", 594, 160, 8, DIM),
                                written("a.png", 594, 482, 8, DANGER)};
    LUDO_CHECK(tab_plays(NULL, 0, 2, bad, COUNT(bad), says, COUNT(says)));
}

/* Each within 60 frames: repainted, where the cell stays, another one added, damaged, so that the
   other takes its place, mended, and the other taken away. */
static void check_a_png_that_changes_is_taken_in(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  PNG("m.png", ROOFTOPS_CAT),
                                  {.frame = 10, .path = "m.png", .text = TWO_REDS},
                                  {.frame = 70, .path = "b.png", .text = BLUES},
                                  {.frame = 130, .path = "m.png", .text = "half of it"},
                                  {.frame = 190, .path = "m.png", .text = REDS},
                                  {.frame = 250, .path = "b.png"}};
    static const held script[] = {NEXT_SPRITE};
    const char *const shows[] = {
        in_frame(61, written("sprite 2", 666, 307, 16, TEXT)),
        in_frame(122, png_named("m.png")),
        in_frame(182, png_named("b.png")),
        in_frame(182, written("m.png", 594, 482, 8, DANGER)),
        in_frame(301, png_named("m.png")),
    };
    LUDO_CHECK(tab_plays(script, 2, 70, folder, COUNT(folder), shows, 1));
    LUDO_CHECK(pixel_at(AFTER(0, 1)) == RED);
    LUDO_CHECK(tab_plays(script, 2, 310, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(AFTER(0, 1)) == RED);
}

/* A paint program saves the PNG that is shown, and the tools read half of it. Another one is shown
   until it is whole, and then the same cell of it again, unless the author went to another in
   between. */
static void check_a_png_that_is_read_half_written_comes_back(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  PNG("a.png", BLUES),
                                  PNG("m.png", ROOFTOPS_CAT),
                                  PNG("z.png", PINKS),
                                  {.frame = 30, .path = "m.png", .text = "half of it"},
                                  {.frame = 90, .path = "m.png", .text = TWO_REDS}};
    static const held waits[] = {WAIT(3), NEXT_PNG, NEXT_SPRITE, WAIT(120)};
    static const held goes_on[] = {WAIT(3), NEXT_PNG, NEXT_SPRITE, WAIT(60), NEXT_PNG, WAIT(60)};
    const char *const shows[] = {
        in_frame(60, png_named("m.png")),
        in_frame(62, png_named("z.png")),
        in_frame(122, png_named("m.png")),
        in_frame(122, written("sprite 2", 666, 307, 16, TEXT)),
    };
    LUDO_CHECK(tab_plays(waits, COUNT(waits), 122, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(AFTER(0, 1)) == RED);
    const char *const stays[] = {in_frame(62, png_named("z.png")), in_frame(69, png_named("a.png")),
                                 in_frame(125, png_named("a.png"))};
    LUDO_CHECK(tab_plays(goes_on, COUNT(goes_on), 125, folder, COUNT(folder), stays, COUNT(stays)));
}

/* One that is added later is shown. */
static void check_a_folder_without_a_png_says_so(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  PNG("libs/nekomata/keys.png", REDS),
                                  {.frame = 10, .path = "red.png", .text = REDS}};
    const char *const shows[] = {
        in_frame(1, written("This folder has no PNG.", 594, 160, 8, DIM)),
        in_frame(1, written("Those in libs/ do not count.", 594, 174, 8, DIM)),
        in_frame(61, png_named("red.png")),
    };
    LUDO_CHECK(tab_plays(NULL, 0, 61, folder, COUNT(folder), shows, COUNT(shows)));
}

#define NOTICE(line, words) written(words, 594, 473 + 9 * (line), 8, DANGER)

/* More than the tools look at. They say so on the tab: with nothing else to say, beside a PNG that
   cannot be read, and where the first palette is made of them. */
static void check_too_many_pngs_are_told(void) {
    static char names[130][8];
    static file_change folder[131];
    static const char first[] = "only the first 128 PNGs are read";
    for (size_t i = 0; i < COUNT(names); i++) {
        (void)snprintf(names[i], sizeof names[i], "%zu.png", i + 100);
        folder[i] = (file_change)PNG(names[i], REDS);
    }
    folder[130] = (file_change)ROOFTOPS;
    const char *const shows[] = {NOTICE(0, first)};
    LUDO_CHECK(tab_plays(NULL, 0, 2, folder, COUNT(folder), shows, COUNT(shows)));
    folder[3].text = "nothing";
    const char *const with_bad[] = {NOTICE(0, "skipped, as 1 cannot be read:"),
                                    NOTICE(1, "103.png"), NOTICE(2, first)};
    LUDO_CHECK(tab_plays(NULL, 0, 6, folder, COUNT(folder), with_bad, COUNT(with_bad)));
    const char *const without_a_palette[] = {
        NOTICE(2, first),
        written("These are the colours of its first 128 PNGs. A change makes the file.", 30, 119, 8,
                DIM)};
    LUDO_CHECK(tab_plays(NULL, 0, 130, folder, COUNT(names), without_a_palette, 2));
}

/* A path of more than 120 bytes: the PNG is as good as any, and only the tools have no room for it.
   With one that cannot be read both are told. */
static void check_a_path_that_is_too_long_is_told(void) {
    static char path[2][160];
    for (size_t i = 0; i < COUNT(path); i++) {
        (void)memset(path[i], 'd', 140);
        (void)snprintf(path[i] + 120, 40, "/a_long_way_down_%zu.png", i);
    }
    static const file_change bad = PNG("z.png", "nothing");
    file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG(path[0], BLUES), PNG("m.png", REDS), bad};
    const char *const one[] = {NOTICE(0, "skipped: 1 path is too long:"),
                               NOTICE(1, "dddddddddddd/a_long_way_down_0.png"),
                               in_frame(61, png_named("m.png"))};
    const play how = tab_play(NULL, 0, 62, folder, 4, one, COUNT(one));
    LUDO_CHECK(never_does("tools.ludo", how, "cannot be read"));
    const char *const both[] = {NOTICE(0, "1 unreadable, 1 path too long:"), NOTICE(1, "z.png")};
    LUDO_CHECK(tab_plays(NULL, 0, 4, folder, 5, both, COUNT(both)));
    folder[4] = (file_change)PNG(path[1], BLUES);
    const char *const two[] = {NOTICE(0, "skipped: 2 paths are too long:")};
    LUDO_CHECK(tab_plays(NULL, 0, 4, folder, 5, two, COUNT(two)));
    const char *const alone[] = {written("None of the PNGs can be used.", 594, 160, 8, DIM)};
    LUDO_CHECK(tab_plays(NULL, 0, 4, folder, 3, alone, COUNT(alone)));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_cat_is_shown_before_and_after();
    check_the_cat_is_as_in_the_game();
    check_cells_that_draw_nothing_are_skipped();
    check_a_png_that_draws_nothing_says_so();
    check_the_size_of_a_cell_is_kept();
    check_a_large_cell_fits();
    check_off_palette_pixels_are_marked();
    check_a_click_on_a_pixel_selects_its_slot();
    check_without_a_palette_nothing_is_marked();
    check_the_arrows_go_to_other_pngs();
    check_what_cannot_be_read_is_named_and_skipped();
    check_a_png_that_changes_is_taken_in();
    check_a_png_that_is_read_half_written_comes_back();
    check_a_folder_without_a_png_says_so();
    check_too_many_pngs_are_told();
    check_a_path_that_is_too_long_is_told();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
