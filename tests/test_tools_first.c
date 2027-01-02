/* The first palette of a game, which the tools make from the colours of its PNGs, and the colours
   that are off the palette, each with a button that adds it. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

enum { TEXT = 0xd4d4d4, DIM = 0xbcbcbc, DANGER = 0xe06c6c };
enum { DARK_BLUE = 0x1d2b53, RED = 0xff004d, PINK = 0xff77a8, PEACH = 0xffccaa, GREEN = 0x00aa33 };

static const ludo_key enter[] = {LUDO_KEY_ENTER};
static const ludo_key undo[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};

#define PNG(name, rows) {.path = (name), .text = (rows)}
#define THE_CAT PNG("art/sprites.png", ROOFTOPS_CAT)

/* The button that makes the file, and the first two that add a colour. */
#define MAKE CLICK(700, 114)
#define ADD_FIRST CLICK(640, 524)
#define ADD_SECOND CLICK(780, 524)
/* The hex value of the first slot, which is selected. */
#define SET_FIRST(words) CLICK(960, 310), TYPE(words), KEYS(enter), WAIT(1)

#define NO_FILE written("This folder has no palette.ludo", 30, 99, 16, DIM)
#define FROM_PNGS                                                                                  \
    written("These are the colours of its PNGs. The first change makes the file.", 30, 119, 8, DIM)
/* The message's first line and its second. */
#define SAID(words) written(words, 850, 654, 8, TEXT)
#define SAID_BELOW(words) written(words, 850, 666, 8, TEXT)

/* One of four swatches in a row, and its name below it. */
static const char *swatch(unsigned place, uint32_t colour) {
    static const float x[] = {42, 175, 309, 442};
    static const float w[] = {121, 122, 121, 122};
    return filled(x[place], 136, w[place], 504, colour);
}
#define NAMED(place, name) written(name, place, 644, 8, DIM)

/* The colour and the words of a button that adds one. */
#define OFFERS_TO_ADD(colour) filled(597, 515, 40, 20, colour)

static play tab_play(const held *script, size_t script_count, unsigned frames,
                     const file_change *folder, size_t files, const char *const *shows,
                     size_t show_count) {
    return (play){.frames = frames,
                  .script = script,
                  .script_count = script_count,
                  .changes = folder,
                  .change_count = files,
                  .shows = shows,
                  .show_count = show_count};
}

static bool has(const char *part) { return strstr(left_behind.palette, part) != NULL; }

/* ---- The first palette ------------------------------------------------------------------- */

/* What the cat has, by use. Nothing is written in two seconds. */
#define CATS_FILE                                                                                  \
    "use \"nekomata\"\n\n"                                                                         \
    "pub const SLOTS: [4]nekomata.PaletteSlot = {\n"                                               \
    "  { name = \"dark_blue\", painted = 0x1d2b53, colour = 0x1d2b53 },\n"                         \
    "  { name = \"peach\",     painted = 0xffccaa, colour = 0xffccaa },\n"                         \
    "  { name = \"red\",       painted = 0xff004d, colour = 0xff004d },\n"                         \
    "  { name = \"pink\",      painted = 0xff77a8, colour = 0xff77a8 },\n"                         \
    "}\n\n"                                                                                        \
    "pub fn dark_blue() -> $.Color  nekomata.colour(SLOTS[0]) end\n"                               \
    "pub fn peach() -> $.Color      nekomata.colour(SLOTS[1]) end\n"                               \
    "pub fn red() -> $.Color        nekomata.colour(SLOTS[2]) end\n"                               \
    "pub fn pink() -> $.Color       nekomata.colour(SLOTS[3]) end\n"

static void check_rooftops_gets_its_colours_by_name(void) {
    static const file_change folder[] = {THE_LIBRARY, THE_CAT};
    const char *const shows[] = {
        in_frame(1, NO_FILE),
        in_frame(1, FROM_PNGS),
        in_frame(1, swatch(0, DARK_BLUE)),
        in_frame(1, NAMED(42, "dark_blue")),
        in_frame(1, swatch(1, PEACH)),
        in_frame(1, NAMED(175, "peach")),
        in_frame(1, swatch(2, RED)),
        in_frame(1, NAMED(309, "red")),
        in_frame(1, swatch(3, PINK)),
        in_frame(1, NAMED(442, "pink")),
        in_frame(1, written("Make the file", 626, 106, 16, TEXT)),
        in_frame(122, NO_FILE),
    };
    const play how = tab_play(NULL, 0, 122, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0 && !left_behind.has_palette);
}

static void check_the_button_makes_the_file(void) {
    static const file_change folder[] = {THE_LIBRARY, THE_CAT};
    static const held script[] = {WAIT(1), MAKE, KEYS(undo), MAKE};
    const char *const shows[] = {in_frame(3, written("4 slots in palette.ludo", 30, 99, 16, DIM))};
    const play how = tab_play(script, COUNT(script), 70, folder, COUNT(folder), shows, 1);
    LUDO_CHECK(never_does("tools.ludo", how, "by another program"));
    LUDO_CHECK(left_behind.writes == 1 && strcmp(left_behind.palette, CATS_FILE) == 0);
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* The change is a step, and taking it back leaves the file with the first palette. */
static void check_the_first_change_makes_the_file(void) {
    static const file_change folder[] = {THE_LIBRARY, THE_CAT};
    static const held script[] = {WAIT(1), SET_FIRST("f0a050"), KEYS(undo)};
    const char *const shows[] = {in_frame(4, NO_FILE),
                                 in_frame(5, written("4 slots in palette.ludo", 30, 99, 16, DIM))};
    play how = tab_play(script, COUNT(script), 6, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1 && has("painted = 0x1d2b53, colour = 0xf0a050"));
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
    how.frames = 9;
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, CATS_FILE) == 0);
}

/* The green is no colour of Pico-8's. See-through pixels have a colour too, which does not count,
   and half see-through ones count as their colour. */
static void check_what_counts(void) {
    static const file_change folder[] = {
        THE_LIBRARY, PNG("a.png", PICTURE "xxxsssss.....\n"), PNG("b/c.PNG", PICTURE "RR\n"),
        PNG("libs/nekomata/keys.png", PICTURE "ppppppppp\n"), PNG("damaged.png", "nothing")};
    static const held script[] = {WAIT(4), MAKE};
    const play how = tab_play(script, COUNT(script), 6, folder, COUNT(folder), NULL, 0);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(has("SLOTS: [2]"));
    LUDO_CHECK(has("{ name = \"colour_1\", painted = 0x00aa33, colour = 0x00aa33 },\n"
                   "  { name = \"red\",      painted = 0xff004d, colour = 0xff004d },\n"));
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* In SHADES 300, shade n is in n + 1 pixels, so 0 to 43 are the ones used least. */
static void check_the_256_used_most_are_taken(void) {
    static const file_change folder[] = {THE_LIBRARY, PNG("many.png", SHADES "300")};
    static const held script[] = {WAIT(20), MAKE};
    const char *const shows[] = {
        in_frame(20, NO_FILE),
        in_frame(20, written("Its PNGs have 300 colours: these are the 256 used most.", 30, 119, 8,
                             DIM)),
        in_frame(20, written("44 colours off the palette", 594, 494, 8, DIM)),
    };
    const play how = tab_play(script, COUNT(script), 22, folder, COUNT(folder), shows, 3);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(has("SLOTS: [256]"));
    LUDO_CHECK(has("{ name = \"colour_1\",   painted = 0x40012b, colour = 0x40012b },"));
    LUDO_CHECK(has("{ name = \"colour_256\", painted = 0x40002c, colour = 0x40002c },"));
    LUDO_CHECK(!has("0x40002b"));
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* A photograph has more colours than are kept at once: those with few pixels are forgotten, and the
   sprites' stay, whether they came before it or after. */
static void check_a_photograph_leaves_the_sprites_colours(void) {
    static const file_change folder[] = {THE_LIBRARY, PNG("a.png", PICTURE "bbbhh\n"),
                                         PNG("b.png", ALL_UNLIKE), PNG("c.png", PICTURE "bhxx\n")};
    static const held script[] = {WAIT(20), MAKE};
    const char *const shows[] = {
        in_frame(20, written("Its PNGs have over 2067 colours: these are the 256 used most.", 30,
                             119, 8, DIM)),
        in_frame(20, written("over 256 off the palette", 594, 494, 8, DIM)),
    };
    const play how = tab_play(script, COUNT(script), 22, folder, COUNT(folder), shows, 2);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(has("{ name = \"dark_blue\",  painted = 0x1d2b53, colour = 0x1d2b53 },\n"
                   "  { name = \"peach\",      painted = 0xffccaa, colour = 0xffccaa },\n"
                   "  { name = \"colour_3\",   painted = 0x00aa33, colour = 0x00aa33 },\n"
                   "  { name = \"colour_4\",   painted = 0x800000, colour = 0x800000 },"));
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* Also where the PNGs that there are have no colour to give. */
static void check_without_a_png_it_is_pico_8s(void) {
    static const file_change none[] = {THE_LIBRARY, PNG("libs/a.png", ROOFTOPS_CAT)};
    static const file_change empty[] = {THE_LIBRARY, PNG("a.png", PICTURE "s..\n")};
    static const held script[] = {WAIT(1), MAKE};
    const char *const shows[] = {
        in_frame(1, written("No PNG gives a colour: these are Pico-8's sixteen, for code only.", 30,
                            119, 8, DIM))};
    play how = tab_play(script, COUNT(script), 3, none, COUNT(none), shows, 1);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(has("SLOTS: [16]") && !has("painted"));
    LUDO_CHECK(has("{ name = \"black\",       colour = 0x000000 },\n"
                   "  { name = \"dark_blue\",   colour = 0x1d2b53 },\n"));
    LUDO_CHECK(has("{ name = \"peach\",       colour = 0xffccaa },\n}\n"));
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
    how.changes = empty;
    how.change_count = COUNT(empty);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(has("SLOTS: [16]") && !has("painted"));
}

/* 90 000 pixels are not gone through in one frame, and until they are, the tab says so. */
static void check_a_large_sheet_takes_its_time(void) {
    static const file_change folder[] = {THE_LIBRARY, PNG("many.png", SHADES "300")};
    const char *const looking = written("Looking for the colours of its PNGs ...", 30, 119, 8, DIM);
    const char *const shows[] = {in_frame(1, looking)};
    const play how = tab_play(NULL, 0, 20, folder, COUNT(folder), shows, 1);
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(20, looking)));
    LUDO_CHECK(
        never_does("tools.ludo", how, in_frame(1, written("Make the file", 626, 106, 16, TEXT))));
}

/* ---- Meetings with other programs ----------------------------------------------------------- */

/* One that comes while the first palette is shown, with a field open or not, wins over it, and so
   does one that comes just before the button's write. */
static void check_a_file_that_appears_wins(void) {
    const file_change folder[] = {THE_LIBRARY, THE_CAT, {30, "palette.ludo", rooftops(), 0, 0}};
    static const held typing[] = {WAIT(1), CLICK(960, 310), TYPE("f0a")};
    static const held making[] = {WAIT(30), MAKE};
    const char *const ten = written("10 slots in palette.ludo", 30, 99, 16, DIM);
    const char *const made = SAID("palette.ludo was made by another program and was");
    const char *const after_typing[] = {
        in_frame(60, NO_FILE), in_frame(61, ten), in_frame(61, made),
        in_frame(61, SAID_BELOW("read. Your unfinished change is dropped."))};
    const char *const after_making[] = {in_frame(31, NO_FILE), in_frame(32, ten),
                                        in_frame(32, made)};
    play how = tab_play(NULL, 0, 61, folder, COUNT(folder), after_typing, 3);
    LUDO_CHECK(never_does("tools.ludo", how, "unfinished"));
    LUDO_CHECK(left_behind.writes == 0);
    how = tab_play(typing, COUNT(typing), 61, folder, COUNT(folder), after_typing, 4);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
    how = tab_play(making, COUNT(making), 40, folder, COUNT(folder), after_making, 3);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* The first palette is shown in its place, which writes nothing, whatever was under way. Undo has
   nothing to bring back. The button does write. */
static void check_a_deleted_file_is_not_written_by_itself(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, THE_CAT, {.frame = 10, .path = "palette.ludo"}};
    static const held script[] = {CLICK(960, 310), TYPE("f0a050"), KEYS(enter),
                                  WAIT(1),         PRESS(60, 200), WAIT(60),
                                  KEYS(undo),      WAIT(2),        MAKE};
    const char *const shows[] = {
        in_frame(61, SAID("palette.ludo was deleted by another program.")),
        in_frame(61, FROM_PNGS),
        in_frame(61, swatch(0, DARK_BLUE)),
        in_frame(71, NO_FILE),
    };
    play how = tab_play(script, COUNT(script), 71, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1 && !left_behind.has_palette);
    how.frames = 73;
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, CATS_FILE) == 0);
}

/* A file that is there and cannot be read is not replaced, nor one with something else in it: their
   slots are not known, so no colour is said to be off them. */
static void check_an_unreadable_file_is_no_missing_one(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, THE_CAT};
    static const file_change odd[] = {
        {.path = "palette.ludo", .text = "fn f() end\n"}, THE_LIBRARY, THE_CAT};
    static const held script[] = {WAIT(1), MAKE, ADD_FIRST, WAIT(60), MAKE, ADD_FIRST};
    const char *const shows[] = {
        in_frame(61, written("palette.ludo is read-only", 30, 99, 16, DANGER))};
    play how = tab_play(script, COUNT(script), 70, folder, COUNT(folder), shows, 1);
    reads_fail = true;
    LUDO_CHECK(never_does("tools.ludo", how, "text='Make the file'"));
    LUDO_CHECK(left_behind.writes == 0);
    reads_fail = false;
    how.changes = odd;
    LUDO_CHECK(never_does("tools.ludo", how, "off the palette"));
    LUDO_CHECK(left_behind.writes == 0);
}

/* The write fails, and the next art changes nothing of what the author has done. */
static void check_a_change_that_was_not_saved_stays(void) {
    static const file_change folder[] = {THE_LIBRARY,
                                         THE_CAT,
                                         {.failing_writes = LUDO_FILE_FAILED},
                                         {30, "new.png", PICTURE "x\n", 0, 0},
                                         {.frame = 70}};
    static const held script[] = {WAIT(1), SET_FIRST("f0a050"), WAIT(65), ADD_FIRST};
    const char *const shows[] = {
        in_frame(6, written("not saved", 890, 99, 16, DANGER)),
        in_frame(61, swatch(0, 0xf0a050)),
        in_frame(61, OFFERS_TO_ADD(GREEN)),
    };
    const play how =
        tab_play(script, COUNT(script), 75, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(has("SLOTS: [5]") && has("painted = 0x1d2b53, colour = 0xf0a050"));
}

/* ---- Colours that are off the palette ------------------------------------------------------- */

/* A PNG with a green is painted over the cat's while the tools are open. Its colour is there within
   a second, and adding it is one step. */
static void check_a_painted_colour_joins_in(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, THE_CAT, {30, "art/sprites.png", PICTURE "bbxh\n", 0, 0}};
    static const held script[] = {WAIT(61), ADD_FIRST, WAIT(1), KEYS(undo)};
    const char *const shows[] = {
        in_frame(61, written("1 colour off the palette", 594, 494, 8, DIM)),
        in_frame(61, OFFERS_TO_ADD(GREEN)),
        in_frame(61, written("add 00aa33", 642, 521, 8, TEXT)),
        in_frame(63, written("slot 11 of 11", 890, 126, 16, TEXT)),
        in_frame(63, written("colour_11", 890, 150, 8, TEXT)),
        in_frame(65, written("slot 1 of 10", 890, 126, 16, TEXT)),
        in_frame(65, OFFERS_TO_ADD(GREEN)),
    };
    play how = tab_play(script, COUNT(script), 63, folder, COUNT(folder), shows, 5);
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(60, OFFERS_TO_ADD(GREEN))));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(63, OFFERS_TO_ADD(GREEN))));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(has("{ name = \"colour_11\",   painted = 0x00aa33, colour = 0x00aa33 },\n}"));
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
    how = tab_play(script, COUNT(script), 66, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* Pico-8's colours get their names here too, unless another slot has it. */
static void check_an_added_colour_gets_its_name(void) {
    static const file_change folder[] = {
        {.path = "palette.ludo",
         .text = "use \"nekomata\"\npub const SLOTS: [1]nekomata.PaletteSlot = {\n"
                 "  { name = \"red\", colour = 0xff004d },\n}\n"},
        THE_LIBRARY,
        PNG("a.png", PICTURE "pprbbb\n")};
    static const held script[] = {WAIT(1), ADD_SECOND, WAIT(1), ADD_SECOND, WAIT(1), ADD_FIRST};
    const play how = tab_play(script, COUNT(script), 10, folder, COUNT(folder), NULL, 0);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 3);
    LUDO_CHECK(has("  { name = \"red\",                           colour = 0xff004d },\n"
                   "  { name = \"pink\",      painted = 0xff77a8, colour = 0xff77a8 },\n"
                   "  { name = \"colour_3\",  painted = 0xff004d, colour = 0xff004d },\n"
                   "  { name = \"dark_blue\", painted = 0x1d2b53, colour = 0x1d2b53 },\n}"));
}

/* A colour is no longer listed when the last PNG that has it is gone, and the others' stay. */
static void check_a_colour_goes_with_its_png(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  PNG("a.png", PICTURE "x\n"),
                                  PNG("b.png", SHADES "1"),
                                  {.frame = 30, .path = "a.png"}};
    const char *const shows[] = {
        in_frame(60, written("2 colours off the palette", 594, 494, 8, DIM)),
        in_frame(62, written("1 colour off the palette", 594, 494, 8, DIM)),
        in_frame(62, OFFERS_TO_ADD(0x400000)),
    };
    const play how = tab_play(NULL, 0, 62, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
}

/* Ten have room, and arrows show the others. With 256 slots none can be added. */
static void check_more_than_ten_have_pages(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG("a.png", SHADES "12")};
    static const file_change full[] = {THE_LIBRARY, PNG("many.png", SHADES "300")};
    static const held script[] = {WAIT(1), CLICK(852, 498), CLICK(852, 498), ADD_SECOND, WAIT(1)};
    static const held one_more[] = {WAIT(20), ADD_FIRST};
    const char *const shows[] = {
        in_frame(1, OFFERS_TO_ADD(0x40000b)),
        in_frame(3, OFFERS_TO_ADD(0x400001)),
        in_frame(7, written("11 colours off the palette", 594, 494, 8, DIM)),
    };
    const char *const refused[] = {in_frame(22, SAID("A palette has 256 slots at most."))};
    play how = tab_play(script, COUNT(script), 7, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(has("painted = 0x400000") && has("SLOTS: [11]"));
    how = tab_play(one_more, COUNT(one_more), 23, full, COUNT(full), refused, 1);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
}

/* The palette that is offered follows the art until the author has made it theirs. */
static void check_the_offer_follows_the_art(void) {
    static const file_change folder[] = {THE_LIBRARY, {30, "art/sprites.png", ROOFTOPS_CAT, 0, 0}};
    const char *const shows[] = {
        in_frame(60, written("black", 42, 246, 8, DIM)),
        in_frame(61, swatch(0, DARK_BLUE)),
        in_frame(61, FROM_PNGS),
    };
    const play how = tab_play(NULL, 0, 61, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_rooftops_gets_its_colours_by_name();
    check_the_button_makes_the_file();
    check_the_first_change_makes_the_file();
    check_what_counts();
    check_the_256_used_most_are_taken();
    check_a_photograph_leaves_the_sprites_colours();
    check_without_a_png_it_is_pico_8s();
    check_a_large_sheet_takes_its_time();
    check_a_file_that_appears_wins();
    check_a_deleted_file_is_not_written_by_itself();
    check_an_unreadable_file_is_no_missing_one();
    check_a_change_that_was_not_saved_stays();
    check_a_painted_colour_joins_in();
    check_an_added_colour_gets_its_name();
    check_a_colour_goes_with_its_png();
    check_more_than_ten_have_pages();
    check_the_offer_follows_the_art();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
