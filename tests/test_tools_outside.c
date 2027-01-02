/* What the tools do when another program changes, damages or deletes palette.ludo. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

enum { GREEN = 0x00aa55 };

/* Rooftops' second palette slot, and where the hex value of the selected one is. */

#define READ_AGAIN SAID("palette.ludo was changed by another program and")

/* The tools look in frame 1 and then once in 60 frames, so a change before frame 62 is the one
   that waits longest. */
static void check_an_edit_shows_within_a_second(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 62, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {SET_DARK_BLUE("f0a050"), WAIT(120), KEYS(undo)};
    const char *const shows[] = {
        in_frame(61, DARK_BLUE_IS(ORANGE)),
        in_frame(121, DARK_BLUE_IS(GREEN)),
        in_frame(121, written("colour 2 of 10", 890, 126, 16, TEXT)),
        in_frame(121, READ_AGAIN),
        in_frame(121, SAID_BELOW("was read again.")),
        in_frame(132, DARK_BLUE_IS(GREEN)), /* there is nothing to undo */
    };
    const play how = {.frames = 132,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1 && strcmp(left_behind.palette, EDITED) == 0);
}

#define DROPPED_BELOW SAID_BELOW("was read again. Your unfinished change is")

/* The edit comes in the frame that has Enter, long before the next look. */
static void check_an_edit_just_before_a_write_wins(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 6, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {SET_DARK_BLUE("f0a050"), SET_DARK_BLUE("f0a050")};
    const char *const shows[] = {
        in_frame(6, DARK_BLUE_IS(GREEN)),
        in_frame(6, READ_AGAIN),
        in_frame(6, DROPPED_BELOW),
        in_frame(14, DARK_BLUE_IS(ORANGE)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 8, folder, COUNT(folder), shows, 3));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, EDITED) == 0);
    LUDO_CHECK(tab_plays(script, COUNT(script), 16, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
}

/* Undoing writes too, so it looks as well. */
static void check_an_edit_just_before_an_undo_wins(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 9, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {SET_DARK_BLUE("f0a050"), KEYS(undo), KEYS(undo)};
    const char *const shows[] = {in_frame(9, DARK_BLUE_IS(GREEN)), in_frame(9, READ_AGAIN),
                                 in_frame(12, DARK_BLUE_IS(GREEN))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 12, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1 && strcmp(left_behind.palette, EDITED) == 0);
}

/* The field closes, so what is typed after it and Enter go nowhere. The next change is made to
   what the file has now. */
static void check_an_edit_in_the_middle_of_typing(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 30, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {SELECT_DARK_BLUE, OPEN_HEX,       TYPE("f0a"), WAIT(55),
                                  TYPE("050"),      KEYS(enter),    WAIT(1),     CLICK(60, 200),
                                  OPEN_HEX,         TYPE("111111"), KEYS(enter)};
    const char *const shows[] = {
        in_frame(60, written("f0a", 958, 305, 16, TEXT)),
        in_frame(61, written("00aa55", 958, 305, 16, TEXT)),
        in_frame(61, DROPPED_BELOW),
        in_frame(64, DARK_BLUE_IS(GREEN)),
        in_frame(71, filled(42, 136, 121, 150, 0x111111)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 74, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.palette, "colour = 0x111111") != NULL);
    LUDO_CHECK(strstr(left_behind.palette, "colour = 0x00aa55") != NULL);
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* tests/palette_outside.ludo, which begins a change as a drag does and never ends it. */
static void check_an_edit_drops_any_change_that_has_begun(void) {
    const file_change folder[] = {ROOFTOPS,
                                  {.frame = 2, .path = "palette.ludo", .text = EDITED},
                                  {.frame = 5, .failing = LUDO_FILE_FAILED},
                                  {.frame = 7}};
    static const char *const shows[] = {"line='the change is dropped'",
                                        "line='and it works again'"};
    const play how = {.frames = 7,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("palette_outside.ludo", &how));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, EDITED) == 0);
}

/* Dark blue's red is dragged from 29 to 80 when the edit comes. The cursor is let go at the next
   look, and the hand that drags on turns nothing. The dials still show red, green and blue, and the
   next drag begins with what the file has now. */
static void check_an_edit_in_the_middle_of_a_dials_drag(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 58, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {
        SELECT_DARK_BLUE,   CLICK(1130, 310),   WAIT(50),           PRESS(934, 402),
        DRAG(934, 402, 30), DRAG(934, 402, 0),  DRAG(934, 402, 0),  DRAG(934, 402, 0),
        DRAG(934, 402, 0),  DRAG(934, 402, 0),  DRAG(934, 402, 30), POINT(934, 402), /* 56 to 63 */
        PRESS(934, 402),    DRAG(934, 402, 30), LET_GO(934, 402),
    };
    const char *const shows[] = {
        in_frame(60, DARK_BLUE_IS(0x502b53)),
        in_frame(61, DARK_BLUE_IS(GREEN)),
        in_frame(61, DROPPED_BELOW),
        in_frame(61, "release_pointer_lock"),
        in_frame(61, written("colour 2 of 10", 890, 126, 16, TEXT)),
        in_frame(61, written("R", 926, 446, 16, 0xe84848)),
        in_frame(63, DARK_BLUE_IS(GREEN)),
        in_frame(66, DARK_BLUE_IS(0x33aa55)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 63, folder, COUNT(folder), shows, 7));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, EDITED) == 0);
    LUDO_CHECK(tab_plays(script, COUNT(script), 67, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
}

/* Dark blue is on its way to the first place when the edit comes. It is let go there, and stays
   where the file has it. */
static void check_an_edit_in_the_middle_of_a_slots_drag(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 58, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {
        WAIT(54),
        PRESS(200, 200),
        {.frames = 7,
         .pointer = {.position = {60, 200}, .over = true, .down = 1u << LUDO_POINTER_LEFT}},
        POINT(60, 200), /* in 63 */
    };
    const char *const lands = outlined(42, 136, 121, 150, 5, 0x569cd6);
    const char *const shows[] = {
        in_frame(60, lands),
        in_frame(61, DARK_BLUE_IS(GREEN)),
        in_frame(61, DROPPED_BELOW),
        in_frame(64, DARK_BLUE_IS(GREEN)),
        in_frame(64, written("colour 2 of 10", 890, 126, 16, TEXT)),
    };
    const play how = {.frames = 64,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(61, lands)));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, EDITED) == 0);
}

/* A name and a dial's number that are being typed are unfinished as well. */
static void check_an_edit_closes_every_field(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 30, .path = "palette.ludo", .text = EDITED}};
    static const held name[] = {SELECT_DARK_BLUE, CLICK(1000, 153), TYPE("glow")};
    static const held number[] = {SELECT_DARK_BLUE, CLICK(934, 402), CLICK(934, 402), TYPE("12")};
    const char *const shows[] = {in_frame(61, DROPPED_BELOW), in_frame(61, DARK_BLUE_IS(GREEN)),
                                 in_frame(60, outlined(884, 145, 366, 18, 1, 0x569cd6)),
                                 in_frame(60, outlined(890, 465, 88, 30, 1, 0x569cd6))};
    play how = {.frames = 61,
                .script = name,
                .script_count = COUNT(name),
                .changes = folder,
                .change_count = COUNT(folder),
                .shows = shows,
                .show_count = 3};
    LUDO_CHECK(
        never_does("tools.ludo", how, in_frame(61, outlined(884, 145, 366, 18, 1, 0x569cd6))));
    how.script = number;
    how.script_count = COUNT(number);
    const char *const of_number[] = {shows[0], shows[1], shows[3]};
    how.shows = of_number;
    LUDO_CHECK(
        never_does("tools.ludo", how, in_frame(61, outlined(890, 465, 88, 30, 1, 0x569cd6))));
}

/* A change that could not be saved is dropped as well, and nothing is "not saved" any more. */
static void check_an_edit_drops_what_was_not_saved(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  {.failing_writes = LUDO_FILE_FAILED},
                                  {.frame = 30, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {SET_DARK_BLUE("f0a050")};
    const char *const not_saved = written("not saved", 890, 99, 16, DANGER);
    const char *const shows[] = {in_frame(60, DARK_BLUE_IS(ORANGE)), in_frame(60, not_saved),
                                 in_frame(61, DARK_BLUE_IS(GREEN)), in_frame(61, DROPPED_BELOW)};
    const play how = {.frames = 61,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(61, not_saved)));
}

/* ---- In the frame that reads the edit ------------------------------------------------------- */

/* Two slots, the second of which has one of the PNGs' colours. */
#define TWO_SLOTS(painted)                                                                         \
    "use \"nekomata\"\npub const SLOTS: [2]nekomata.PaletteSlot = {\n"                             \
    "  { name = \"sky\", colour = 0x000000 },\n  { name = \"new\", painted = 0x" painted           \
    ", colour = 0x123456 },\n}\n"

/* A click on a pixel goes by the palette that the file has now: the slot of its colour, or none. */
static void check_a_pixel_is_picked_as_an_edit_comes(void) {
    static const char *const painted[] = {TWO_SLOTS("ff004d"), TWO_SLOTS("00aa33")};
    static const char *const selected[] = {"colour 2 of 2", "colour 1 of 2"};
    static const held script[] = {WAIT(60), CLICK(606, 180), WAIT(1)};
    for (size_t i = 0; i < COUNT(painted); i++) {
        const file_change folder[] = {ROOFTOPS,
                                      THE_LIBRARY,
                                      PNG("cat.png", ROOFTOPS_CAT),
                                      {.frame = 58, .path = "palette.ludo", .text = painted[i]}};
        const char *const shows[] = {in_frame(61, written(selected[i], 890, 126, 16, TEXT)),
                                     in_frame(63, written(selected[i], 890, 126, 16, TEXT))};
        LUDO_CHECK(
            tab_plays(script, COUNT(script), 63, folder, COUNT(folder), shows, COUNT(shows)));
    }
}

/* The edit has the PNG's green, which the button under the pointer offers still: one is enough. */
static void check_a_colour_is_added_as_an_edit_brings_it(void) {
    const file_change folder[] = {
        ROOFTOPS,
        THE_LIBRARY,
        PNG("a.png", PICTURE "x\n"),
        {.frame = 58, .path = "palette.ludo", .text = TWO_SLOTS("00aa33")}};
    static const held script[] = {WAIT(59), CLICK(640, 534), WAIT(1)};
    const char *const shows[] = {in_frame(62, written("colour 2 of 2", 890, 126, 16, TEXT))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 62, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* ---- A file that is damaged, unreadable or gone -------------------------------------------- */

#define READ_ONLY written("palette.ludo is read-only", 30, 99, 16, DANGER)
#define TEN_SLOTS written("10 colours in palette.ludo", 30, 99, 16, DIM)

/* As an editor that saves in place leaves it for a moment: cut in the middle, or empty. */
static void check_a_damaged_file_is_read_only_until_it_is_mended(void) {
    static char half[8192];
    (void)snprintf(half, sizeof half, "%.*s", (int)(strlen(rooftops()) / 4), rooftops());
    const char *const damaged[] = {half, ""};
    static const held script[] = {WAIT(61), SET_DARK_BLUE("f0a050"), WAIT(52),
                                  SET_DARK_BLUE("f0a050")};
    const char *const shows[] = {
        in_frame(61, READ_ONLY),
        in_frame(61, READ_AGAIN),
        in_frame(121, TEN_SLOTS),
        in_frame(121, DARK_BLUE_IS(GREEN)),
        in_frame(127, DARK_BLUE_IS(ORANGE)),
    };
    for (size_t i = 0; i < COUNT(damaged); i++) {
        const file_change folder[] = {ROOFTOPS,
                                      THE_LIBRARY,
                                      {.frame = 30, .path = "palette.ludo", .text = damaged[i]},
                                      {.frame = 90, .path = "palette.ludo", .text = EDITED}};
        LUDO_CHECK(
            tab_plays(script, COUNT(script), 130, folder, COUNT(folder), shows, COUNT(shows)));
        /* The one of the mended file. */
        LUDO_CHECK(left_behind.writes == 1 && is_taken_by_ludo(left_behind.palette));
    }
}

/* Neither by itself nor by the change that was under way. Once it is back it works again. */
static void check_a_deleted_file_is_not_written_again(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  {.frame = 6, .path = "palette.ludo"},
                                  {.frame = 90, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {SET_DARK_BLUE("f0a050"), KEYS(undo), WAIT(111),
                                  SET_DARK_BLUE("f0a050")};
    const char *const shows[] = {
        in_frame(6, written("This folder has no palette.ludo", 30, 99, 16, DIM)),
        in_frame(6, SAID("palette.ludo was deleted by another program.")),
        in_frame(6, SAID_BELOW("Your unfinished change is dropped.")),
        in_frame(121, DARK_BLUE_IS(GREEN)),
        in_frame(127, DARK_BLUE_IS(ORANGE)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 130, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1); /* of the file that is back */
}

/* ---- The tools' own writes ------------------------------------------------------------------- */

/* Two looks later there was no message, and the first change can still be undone. */
static void check_the_tools_own_writes_are_no_edits(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {SET_DARK_BLUE("f0a050"), WAIT(122), KEYS(undo)};
    const char *const shows[] = {in_frame(130, DARK_BLUE_IS(ORANGE)),
                                 in_frame(131, DARK_BLUE_IS(DARK_BLUE))};
    const play how = {.frames = 190,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("tools.ludo", how, "by another program"));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* A game that gets its library while the tools are open is no longer warned. */
static void check_the_library_is_looked_for_again(void) {
    const file_change folder[] = {
        ROOFTOPS,
        {.frame = 30, .path = "libs/nekomata/nekomata.ludo", .text = "library nekomata\n"}};
    const char *const warning = written("palette.ludo will not compile:", 890, 614, 8, DANGER);
    const char *const shows[] = {in_frame(60, warning)};
    const play how = {.frames = 61,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(61, warning)));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_an_edit_shows_within_a_second();
    check_an_edit_just_before_a_write_wins();
    check_an_edit_just_before_an_undo_wins();
    check_an_edit_in_the_middle_of_typing();
    check_an_edit_drops_any_change_that_has_begun();
    check_an_edit_in_the_middle_of_a_dials_drag();
    check_an_edit_in_the_middle_of_a_slots_drag();
    check_an_edit_closes_every_field();
    check_an_edit_drops_what_was_not_saved();
    check_a_pixel_is_picked_as_an_edit_comes();
    check_a_colour_is_added_as_an_edit_brings_it();
    check_a_damaged_file_is_read_only_until_it_is_mended();
    check_a_deleted_file_is_not_written_again();
    check_the_tools_own_writes_are_no_edits();
    check_the_library_is_looked_for_again();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
