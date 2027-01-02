/* A run of wheel turns on a dial, and the repeats of a key that is held, are one change: one step
   of undo and one write, when it ends. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

static const ludo_key alt_right[] = {LUDO_KEY_LEFT_ALT, LUDO_KEY_RIGHT};
static const ludo_key shift[] = {LUDO_KEY_LEFT_SHIFT};

/* Places on the tab: the last two dials and the first, Rooftops' swatches, buttons, the fields. */
#define HUE 934, 402
#define VALUE 1114, 402
#define LIGHT 1204, 402
#define BLACK 60, 200
#define RED_SWATCH 100, 390
#define RESET 1000, 530
#define INSERT 1070, 580
#define HEX 960, 310
#define NAME 1000, 153
#define TAB 70, 40

/* Dark blue, in its swatch and in the file. */
#define DARK_BLUE_IS(colour) filled(175, 136, 122, 150, (colour))
#define ROW(colour) "painted = 0x1d2b53, colour = 0x" colour
#define NUMBER(text) written(text, 890, 126, 16, TEXT)

static bool has(const char *part) { return strstr(left_behind.palette, part) != NULL; }

/* ---- The wheel ------------------------------------------------------------------------------ */

/* Twelve notches, each ten frames after the one before, show at once. They are written half a
   second after the last, and one Ctrl+Z takes all of them back, and the next what was before. */
static void check_a_run_of_the_wheel_is_one_change(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
#define NOTCH ON(WHEEL, LIGHT, 1), WAIT(9)
    static const held script[] = {
        SELECT_DARK_BLUE,
        OPEN_HEX,
        TYPE("f0a050"),
        KEYS(enter),
        WAIT(1), /* to 8 */
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH,
        NOTCH, /* to 128 */
        WAIT(40),
        KEYS(undo) /* in 169 */,
        KEYS(undo) /* in 171 */,
        WAIT(1),
    };
    const char *const shows[] = {
        in_frame(8, DARK_BLUE_IS(ORANGE)),
        in_frame(169, DARK_BLUE_IS(ORANGE)),
        in_frame(171, DARK_BLUE_IS(DARK_BLUE)),
    };
    const play half = tab_play(script, COUNT(script), 120, folder, COUNT(folder), shows, 1);
    LUDO_CHECK(never_does("tools.ludo", half, in_frame(9, DARK_BLUE_IS(ORANGE))));
    LUDO_CHECK(left_behind.writes == 1 && has(ROW("f0a050")));
    LUDO_CHECK(tab_plays(script, COUNT(script), 160, folder, COUNT(folder), shows, 1));
    LUDO_CHECK(left_behind.writes == 2 && !has(ROW("f0a050")));
    LUDO_CHECK(tab_plays(script, COUNT(script), 173, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 4 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* Before its pause is over Ctrl+Z takes it back, and nothing was written. What was before stays. */
static void check_undo_takes_back_a_run_that_goes_on(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {SELECT_DARK_BLUE, ON(WHEEL, LIGHT, 5), ON(WHEEL, LIGHT, 5),
                                  KEYS(undo), WAIT(60)};
    const char *const shows[] = {in_frame(5, DARK_BLUE_IS(DARK_BLUE))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 60, folder, COUNT(folder), shows, 1));
    LUDO_CHECK(left_behind.writes == 0);
}

/* Each thing that can be done next, in the frame after the last notch: the run is finished first
   and is in the file, and the next thing is done too, as a step of its own. */
static void check_a_run_ends_when_something_else_is_done(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, PNG("cat.png", ROOFTOPS_CAT)};
    static const struct {
        const char *what;
        held next[8];
        size_t writes;
        unsigned steps;   /* with the run */
        const char *then; /* is in the file, or NULL */
    } tries[] = {
        {"another slot", {ON(CLICK, BLACK)}, 1, 1, NULL},
        {"another slot, by a pixel", {CLICK(606, 180)}, 1, 1, NULL},
        {"the tab", {ON(CLICK, TAB)}, 1, 1, NULL},
        {"the hex field", {ON(CLICK, HEX), TYPE("111111")}, 1, 1, NULL},
        {"a hex value", {ON(CLICK, HEX), TYPE("111111"), KEYS(enter)}, 2, 2, ROW("111111")},
        {"a name", {ON(CLICK, NAME), TYPE("night"), KEYS(enter)}, 2, 2, "\"night\","},
        {"a button", {ON(CLICK, INSERT)}, 2, 2, "\"colour_3\""},
        {"the painted colour", {ON(CLICK, RESET)}, 2, 2, ROW("1d2b53")},
        {"a ramp", {CLICK_WITH(shift, 370, 390)}, 1, 2, NULL},
        {"a key that moves", {KEYS(alt_right)}, 2, 2, NULL},
        {"a slot's drag",
         {ON(PRESS, BLACK), ON(PRESS, RED_SWATCH), ON(POINT, RED_SWATCH)},
         2,
         2,
         NULL},
        {"another dial", {ON(WHEEL, HUE, 1), WAIT(40)}, 2, 2, NULL},
        {"a dial's drag", {ON(PRESS, HUE), ON(DRAG, HUE, 10), ON(LET_GO, HUE)}, 2, 2, NULL},
        {"a right click", {ON(RIGHT_CLICK, VALUE)}, 1, 2, NULL},
    };
    for (size_t i = 0; i < COUNT(tries); i++) {
        held script[20] = {SELECT_DARK_BLUE, ON(WHEEL, LIGHT, 5), ON(WHEEL, LIGHT, 5)};
        size_t hands = 4;
        size_t frames = 4;
        for (size_t at = 0; at < COUNT(tries[i].next) && tries[i].next[at].frames > 0; at++) {
            script[hands++] = tries[i].next[at];
            frames += tries[i].next[at].frames;
        }
        LUDO_CHECK(tab_plays(script, hands, (unsigned)frames, folder, COUNT(folder), NULL, 0));
        const bool is_good = left_behind.writes == tries[i].writes &&
                             (tries[i].then != NULL ? has(tries[i].then) : !has(ROW("1d2b53")));
        if (!is_good) {
            (void)fprintf(stderr, "after %s: %zu write(s)\n%s", tries[i].what, left_behind.writes,
                          left_behind.palette);
        }
        LUDO_CHECK(is_good);
        /* A field that is open would have the keys. */
        script[hands++] = (held)PRESS(600, 690);
        script[hands++] = (held)POINT(600, 690);
        for (unsigned step = 0; step < tries[i].steps; step++) {
            script[hands++] = (held){.frames = 1, .keys = undo, .key_count = COUNT(undo)};
            script[hands++] = (held)WAIT(1);
        }
        LUDO_CHECK(tab_plays(script, hands, (unsigned)frames + 2 + 2 * tries[i].steps, folder,
                             COUNT(folder), NULL, 0));
        LUDO_CHECK(strcmp(left_behind.palette, rooftops()) == 0);
    }
}

/* ---- A key that is held --------------------------------------------------------------------- */

/* Black goes to the last place, and then half a second more. One Ctrl+Z brings it back, and the
   next its colour. */
static void check_a_held_key_is_one_change(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {
        ON(CLICK, HEX),
        TYPE("111111"),
        KEYS(enter),
        WAIT(1), /* to 6 */
        {.frames = 90, .keys = alt_right, .key_count = COUNT(alt_right)},
        WAIT(2),
        KEYS(undo) /* in 99 */,
        KEYS(undo),
        WAIT(1),
    };
    const char *const shows[] = {
        in_frame(7, NUMBER("slot 2 of 10")),
        in_frame(96, NUMBER("slot 10 of 10")),
        in_frame(99, NUMBER("slot 1 of 10")),
        in_frame(99, filled(42, 136, 121, 150, 0x111111)),
        in_frame(101, filled(42, 136, 121, 150, 0x000000)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 96, folder, COUNT(folder), shows, 2));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(tab_plays(script, COUNT(script), 98, folder, COUNT(folder), shows, 2));
    LUDO_CHECK(left_behind.writes == 2);
    LUDO_CHECK(tab_plays(script, COUNT(script), 102, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 4 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* A press on a swatch while it is held: the run is finished, and the key moves nothing more. */
static void check_a_press_ends_a_held_keys_run(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {
        {.frames = 31, .keys = alt_right, .key_count = COUNT(alt_right)}, /* by two places */
        {.frames = 1,
         .keys = alt_right,
         .key_count = COUNT(alt_right),
         .pointer = {ON(AT, RED_SWATCH), .down = 1u << LUDO_POINTER_LEFT}},
        {.frames = 50, .keys = alt_right, .key_count = COUNT(alt_right)},
        WAIT(1),
        KEYS(undo),
    };
    const char *const shows[] = {in_frame(31, NUMBER("slot 3 of 10")),
                                 in_frame(33, NUMBER("slot 5 of 10")),
                                 in_frame(83, NUMBER("slot 5 of 10"))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 83, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(tab_plays(script, COUNT(script), 85, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* Ctrl+Z while it is held: the slot is back, and stays there though the key is held on. */
static void check_undo_ends_a_held_keys_run(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const ludo_key with_undo[] = {LUDO_KEY_LEFT_ALT, LUDO_KEY_RIGHT, LUDO_KEY_LEFT_CONTROL,
                                         LUDO_KEY_Z};
    static const held script[] = {
        {.frames = 50, .keys = alt_right, .key_count = COUNT(alt_right)},
        {.frames = 1, .keys = with_undo, .key_count = COUNT(with_undo)},
        {.frames = 50, .keys = alt_right, .key_count = COUNT(alt_right)},
        WAIT(2),
    };
    const char *const shows[] = {in_frame(51, NUMBER("slot 1 of 10")),
                                 in_frame(103, NUMBER("slot 1 of 10"))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 103, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* ---- Another program ------------------------------------------------------------------------ */

#define EDITED rooftops_with("colour = 0x1d2b53", "colour = 0x00aa55")

/* As a drag's: an edit that is seen in the middle of a run drops it, and says so. */
static void check_an_edit_from_outside_drops_a_run(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, {58, "palette.ludo", EDITED, 0, 0}};
    static const held wheel[] = {SELECT_DARK_BLUE, WAIT(56), ON(WHEEL, LIGHT, 5),
                                 ON(WHEEL, LIGHT, 5), WAIT(60)};
    static const held key[] = {
        SELECT_DARK_BLUE, WAIT(18), {.frames = 70, .keys = alt_right, .key_count = 2}, WAIT(30)};
    const char *const dropped = SAID_BELOW("was read again. Your unfinished change is");
    const char *const shows[] = {in_frame(61, DARK_BLUE_IS(0x00aa55)), in_frame(61, dropped),
                                 in_frame(110, DARK_BLUE_IS(0x00aa55))};
    LUDO_CHECK(tab_plays(wheel, COUNT(wheel), 110, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, EDITED) == 0);
    LUDO_CHECK(tab_plays(key, COUNT(key), 110, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, EDITED) == 0);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_run_of_the_wheel_is_one_change();
    check_undo_takes_back_a_run_that_goes_on();
    check_a_run_ends_when_something_else_is_done();
    check_a_held_key_is_one_change();
    check_a_press_ends_a_held_keys_run();
    check_undo_ends_a_held_keys_run();
    check_an_edit_from_outside_drops_a_run();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
