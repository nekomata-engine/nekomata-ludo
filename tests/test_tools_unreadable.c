/* What the tools do while palette.ludo is there and cannot be read: what was open stays, can only
   be looked at, and goes on when the file is back and is the same. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

enum { GREEN = 0x00aa55 };

#define READ_ONLY written("palette.ludo is read-only", 30, 99, 16, DANGER)
#define TEN_SLOTS written("10 colours in palette.ludo", 30, 99, 16, DIM)
#define READ_AGAIN SAID("palette.ludo was changed by another program and")
#define DROPPED_BELOW SAID_BELOW("was read again. Your unfinished change is")

#define UNREADABLE_TO(last)                                                                        \
    {.frame = 30, .failing = LUDO_FILE_FAILED}, { .frame = (last) }
#define UNREADABLE UNREADABLE_TO(90)

/* palette_outside.ludo sees that the message comes once, though the file is tried each second. What
   was read stays on the screen, and can be looked at. */
static void check_a_file_that_cannot_be_read_for_a_while(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, UNREADABLE};
    static const held script[] = {SET_DARK_BLUE("f0a050"),
                                  WAIT(62),
                                  CLICK(60, 200),
                                  OPEN_HEX,
                                  WAIT(46),
                                  KEYS(undo) /* in 121 */};
    const char *const shows[] = {
        in_frame(61, READ_ONLY),
        in_frame(61, written("the file could not be read", 30, 119, 8, DANGER)),
        in_frame(61, SAID("palette.ludo can no longer be read.")),
        in_frame(61, DARK_BLUE_IS(ORANGE)),
        in_frame(71, written("colour 1 of 10", 890, 126, 16, TEXT)),
        in_frame(73, SAID("palette.ludo is read-only. Nothing can be")),
        in_frame(121, TEN_SLOTS),
        in_frame(121, SAID("palette.ludo can be read again.")),
        in_frame(121, DARK_BLUE_IS(DARK_BLUE)),
    };
    const play how =
        tab_play(script, COUNT(script), 122, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, "by another program"));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* The change whose write failed is there all the while, and says so, before, in and after the time
   in which nothing can be read. The next change saves both. */
static void check_an_unsaved_change_outlives_an_unreadable_file(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.failing_writes = LUDO_FILE_FAILED}, UNREADABLE};
    static const held script[] = {SET_DARK_BLUE("f0a050"), WAIT(114),   CLICK(60, 200), OPEN_HEX,
                                  TYPE("111111"),          KEYS(enter), WAIT(1)};
    const char *const not_saved = written("not saved", 890, 99, 16, DANGER);
    const char *const shows[] = {
        in_frame(29, not_saved),
        in_frame(61, not_saved),
        in_frame(61, DARK_BLUE_IS(ORANGE)),
        in_frame(61, READ_ONLY),
        in_frame(122, not_saved),
        in_frame(122, TEN_SLOTS),
        in_frame(122, DARK_BLUE_IS(ORANGE)),
    };
    const play how =
        tab_play(script, COUNT(script), 130, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, "by another program"));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(129, not_saved)));
    LUDO_CHECK(left_behind.writes == 2);
    LUDO_CHECK(strstr(left_behind.palette, "painted = 0x1d2b53, colour = 0xf0a050") != NULL);
    LUDO_CHECK(strstr(left_behind.palette, "colour = 0x111111") != NULL);
}

/* A dial's drag and a run of the wheel go on and end, and are not saved. What is typed stays in its
   field, and Enter takes it once the file is back. */
static void check_what_is_under_way_when_a_file_cannot_be_read(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, UNREADABLE};
    const file_change for_longer[] = {ROOFTOPS, THE_LIBRARY, UNREADABLE_TO(100)};
    static const held drag[] = {SELECT_DARK_BLUE,  CLICK(1130, 310),   WAIT(54),
                                PRESS(934, 402),   DRAG(934, 402, 15), DRAG(934, 402, 0),
                                DRAG(934, 402, 0), DRAG(934, 402, 15), LET_GO(934, 402),
                                WAIT(60)};
    static const held wheel[] = {SELECT_DARK_BLUE, CLICK(1130, 310),   WAIT(54), WHEEL(934, 402, 5),
                                 WAIT(1),          WHEEL(934, 402, 5), WAIT(65)};
    static const held typed[] = {SELECT_DARK_BLUE, OPEN_HEX, TYPE("f0a050"), WAIT(60),
                                 KEYS(enter),      WAIT(60), KEYS(enter),    WAIT(1)};
    const char *const not_saved = written("not saved", 890, 99, 16, DANGER);
    const char *const dragged[] = {in_frame(61, READ_ONLY),  in_frame(67, DARK_BLUE_IS(0x502b53)),
                                   in_frame(68, not_saved),  in_frame(125, DARK_BLUE_IS(0x502b53)),
                                   in_frame(125, not_saved), in_frame(125, TEN_SLOTS)};
    const char *const turned[] = {in_frame(61, READ_ONLY), in_frame(95, not_saved),
                                  in_frame(125, DARK_BLUE_IS(0x502b53)), in_frame(125, not_saved)};
    const char *const kept[] = {in_frame(66, SAID("palette.ludo is read-only. Nothing can be")),
                                in_frame(68, written("f0a050", 958, 305, 16, TEXT)),
                                in_frame(68, outlined(950, 298, 120, 30, 1, ACCENT)),
                                in_frame(128, DARK_BLUE_IS(ORANGE)), in_frame(128, TEN_SLOTS)};
    LUDO_CHECK(tab_plays(drag, COUNT(drag), 125, folder, COUNT(folder), dragged, COUNT(dragged)));
    LUDO_CHECK(left_behind.writes == 0);
    LUDO_CHECK(
        tab_plays(wheel, COUNT(wheel), 125, for_longer, COUNT(folder), turned, COUNT(turned)));
    LUDO_CHECK(left_behind.writes == 0);
    LUDO_CHECK(tab_plays(typed, COUNT(typed), 129, folder, COUNT(folder), kept, COUNT(kept)));
    LUDO_CHECK(left_behind.writes == 1);
}

/* It wins as ever, over the change that was not saved too. */
static void check_an_edit_while_a_file_cannot_be_read_wins(void) {
    const file_change folder[] = {ROOFTOPS,
                                  THE_LIBRARY,
                                  {.failing_writes = LUDO_FILE_FAILED},
                                  {.frame = 30, .failing = LUDO_FILE_FAILED},
                                  {.frame = 90},
                                  {.frame = 90, .path = "palette.ludo", .text = EDITED}};
    static const held script[] = {SET_DARK_BLUE("f0a050"), WAIT(112), KEYS(undo), WAIT(1)};
    const char *const shows[] = {
        in_frame(61, DARK_BLUE_IS(ORANGE)), in_frame(121, DARK_BLUE_IS(GREEN)),
        in_frame(121, READ_AGAIN),          in_frame(121, DROPPED_BELOW),
        in_frame(123, DARK_BLUE_IS(GREEN)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 123, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(strcmp(left_behind.palette, EDITED) == 0);
}

/* A file whose version is told and whose bytes cannot be read, as after another user took it: what
   was read before stays. */
static void check_a_changed_file_that_nobody_may_read(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.frame = 2, .path = "palette.ludo", .text = EDITED}};
    const char *const shows[] = {in_frame(61, READ_ONLY), in_frame(61, DARK_BLUE_IS(DARK_BLUE))};
    reads_fail_from = 2;
    LUDO_CHECK(tab_plays(NULL, 0, 61, folder, COUNT(folder), shows, COUNT(shows)));
    reads_fail_from = 0;
}

/* It is tried each second, which is nothing to say. */
static void check_a_file_that_nobody_may_read(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    const char *const shows[] = {in_frame(61, READ_ONLY)};
    const play how = {.frames = 61,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    reads_fail_from = 1;
    LUDO_CHECK(never_does("tools.ludo", how, "can no longer be read"));
    reads_fail_from = 0;
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_file_that_cannot_be_read_for_a_while();
    check_an_unsaved_change_outlives_an_unreadable_file();
    check_what_is_under_way_when_a_file_cannot_be_read();
    check_an_edit_while_a_file_cannot_be_read_wins();
    check_a_changed_file_that_nobody_may_read();
    check_a_file_that_nobody_may_read();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
