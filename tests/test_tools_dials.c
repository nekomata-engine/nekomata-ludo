/* The dials: the colours' maths, a dial by itself, and the four of the Palette tab. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

static void check_the_colours_maths(void) {
    static const char *const shows[] = {"line='the colours' maths is as it should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("palette_colours.ludo", &how));
}

/* ---- A dial by itself ------------------------------------------------------------------ */

enum { BACK = 0x1e1e1e, TEXT = 0xd4d4d4, ACCENT = 0x569cd6, HIGH = 0x333333 };

static const ludo_key enter[] = {LUDO_KEY_ENTER};
static const ludo_key escape[] = {LUDO_KEY_ESCAPE};
static const ludo_key letter_z[] = {LUDO_KEY_Z};
static const ludo_key control[] = {LUDO_KEY_RIGHT_CONTROL};
static const ludo_key shift[] = {LUDO_KEY_LEFT_SHIFT};

#define AT(x, y) .position = {(x), (y)}, .over = true
/* A frame of a drag: the mouse goes up by so many pixels while the pointer stays, as it does when
   the window keeps it. */
#define DRAG(x, y, up)                                                                             \
    {.frames = 1,                                                                                  \
     .pointer = {                                                                                  \
         AT(x, y), .motion = {0, -(float)(up)}, .down = 1u << LUDO_POINTER_LEFT, .locked = true}}
#define DRAG_WITH(list, x, y, up)                                                                  \
    {.frames = 1,                                                                                  \
     .keys = (list),                                                                               \
     .key_count = COUNT(list),                                                                     \
     .pointer = {                                                                                  \
         AT(x, y), .motion = {0, -(float)(up)}, .down = 1u << LUDO_POINTER_LEFT, .locked = true}}
#define LET_GO(x, y) {.frames = 1, .pointer = {AT(x, y), .locked = true}}
#define WHEEL(x, y, away) {.frames = 1, .pointer = {AT(x, y), .scroll = {0, -(float)(away)}}}
#define WHEEL_WITH(list, x, y, away)                                                               \
    {.frames = 1,                                                                                  \
     .keys = (list),                                                                               \
     .key_count = COUNT(list),                                                                     \
     .pointer = {AT(x, y), .scroll = {0, -(float)(away)}}}
#define RIGHT_CLICK(x, y)                                                                          \
    {.frames = 1, .pointer = {AT(x, y), .down = 1u << LUDO_POINTER_RIGHT}}, POINT(x, y)

/* tests/dial.ludo, whose dials are at 100, 100 and 200, 100 and begin at 50 and 4. */
static play dial_play(const held *script, size_t script_count, unsigned frames,
                      const char *const *shows, size_t show_count) {
    return (play){.frames = frames,
                  .script = script,
                  .script_count = script_count,
                  .shows = shows,
                  .show_count = show_count};
}

/* 150 pixels are the whole sweep. The cursor is asked for at the first movement, not at the press,
   and goes back when the button does. What is below the pointer hears nothing of it all, and a
   movement after it turns nothing. */
static void check_a_drag_turns_a_dial(void) {
    static const held script[] = {
        PRESS(110, 90),
        PRESS(110, 90),
        {.frames = 1,
         .pointer = {AT(110, 90), .motion = {40, -15}, .down = 1u << LUDO_POINTER_LEFT}},
        DRAG(110, 90, -30),
        LET_GO(110, 90),
        {.frames = 1, .pointer = {AT(110, 90), .motion = {0, -50}}},
    };
    const char *const shows[] = {
        in_frame(1, "print\tline='0 begun 5000'"),
        in_frame(3, "print\tline='0 turned 6000'"),
        in_frame(3, "request_pointer_lock"),
        in_frame(4, "print\tline='0 turned 4000'"),
        in_frame(5, "print\tline='0 ended 4000'"),
        in_frame(5, "release_pointer_lock"),
    };
    const play how = dial_play(script, COUNT(script), 7, shows, COUNT(shows));
    static const char *const never[] = {"frame 1, request", "frame 2, print",  "frame 2, request",
                                        "frame 4, release", "frame 4, request", "frame 6, print",
                                        "frame 6, release", "line='below'"};
    for (size_t i = 0; i < COUNT(never); i++) {
        LUDO_CHECK(never_does("dial.ludo", how, never[i]));
    }
}

/* The dial stops at its ends, and turns back from there at once. */
static void check_a_dial_has_two_ends(void) {
    static const held script[] = {PRESS(200, 100), DRAG(200, 100, 500), DRAG(200, 100, -50),
                                  DRAG(200, 100, -500), LET_GO(200, 100)};
    const char *const shows[] = {
        in_frame(2, "print\tline='1 turned 900'"),
        in_frame(3, "print\tline='1 turned 600'"),
        in_frame(4, "print\tline='1 turned 0'"),
        in_frame(5, "print\tline='1 ended 0'"),
    };
    const play how = dial_play(script, COUNT(script), 6, shows, COUNT(shows));
    LUDO_CHECK(plays_file("dial.ludo", &how));
}

/* Control makes the same way a tenth. Shift gives round numbers only, and a slow drag gets from one
   to the next. Each can come and go during a drag. */
static void check_control_is_fine_and_shift_snaps(void) {
    static const held script[] = {
        PRESS(100, 100),
        DRAG_WITH(control, 100, 100, 15), /* 51 */
        DRAG_WITH(shift, 100, 100, 1),    /* 51.67 */
        DRAG_WITH(shift, 100, 100, 1),    /* 52.33 */
        DRAG_WITH(shift, 100, 100, 1),    /* 53 */
        DRAG(100, 100, 3),                /* 55 */
        DRAG(100, 100, 1),                /* 55.67 */
        LET_GO(100, 100),
    };
    const char *const shows[] = {
        in_frame(2, "print\tline='0 turned 5100'"), in_frame(3, "print\tline='0 turned 5000'"),
        in_frame(4, "print\tline='0 turned 5000'"), in_frame(5, "print\tline='0 turned 5500'"),
        in_frame(6, "print\tline='0 turned 5500'"), in_frame(7, "print\tline='0 turned 5567'"),
    };
    const play how = dial_play(script, COUNT(script), 9, shows, COUNT(shows));
    LUDO_CHECK(plays_file("dial.ludo", &how));
}

/* A notch is a fiftieth of the sweep. Notches that are too small for the next number add up. */
static void check_the_wheel_turns_a_dial(void) {
    static const held script[] = {
        WHEEL(100, 100, 1),
        WHEEL(100, 100, -2),
        WHEEL_WITH(control, 100, 100, 1),
        WHEEL_WITH(shift, 100, 100, 1),
        WHEEL_WITH(shift, 100, 100, 1),
        WHEEL_WITH(shift, 100, 100, 1),
        WHEEL(200, 100, 1),
        WHEEL(200, 100, 1),
        WHEEL(200, 100, 1),
        WHEEL(125, 125, 1), /* beside the round of the first */
    };
    const char *const shows[] = {
        in_frame(1, "print\tline='0 turned 5200'"), in_frame(2, "print\tline='0 turned 4800'"),
        in_frame(3, "print\tline='0 turned 4820'"), in_frame(4, "print\tline='0 turned 5000'"),
        in_frame(5, "print\tline='0 turned 5000'"), in_frame(6, "print\tline='0 turned 5500'"),
        in_frame(7, "print\tline='1 turned 400'"),  in_frame(8, "print\tline='1 turned 400'"),
        in_frame(9, "print\tline='1 turned 500'"),
    };
    const play how = dial_play(script, COUNT(script), 11, shows, COUNT(shows));
    LUDO_CHECK(never_does("dial.ludo", how, "frame 10, print"));
    LUDO_CHECK(never_does("dial.ludo", how, "begun"));
}

static void check_a_right_click_asks_for_a_reset(void) {
    static const held script[] = {RIGHT_CLICK(200, 110), RIGHT_CLICK(300, 110)};
    const char *const shows[] = {in_frame(1, "print\tline='1 reset 0'")};
    const play how = dial_play(script, COUNT(script), 5, shows, COUNT(shows));
    LUDO_CHECK(never_does("dial.ludo", how, "frame 3, print"));
    LUDO_CHECK(never_does("dial.ludo", how, "turned"));
}

/* The second press within 0.3 seconds. It begins no drag. */
static void check_a_double_click_opens_a_field(void) {
    static const held script[] = {
        CLICK(200, 100), WAIT(10), CLICK(200, 100), TYPE("7"), WAIT(1), KEYS(enter), WAIT(1),
    };
    const char *const shows[] = {
        in_frame(13, filled(156, 163, 88, 30, BACK)),
        in_frame(13, outlined(156, 163, 88, 30, 1, ACCENT)),
        in_frame(13, written("4", 164, 170, 16, BACK)),
        in_frame(15, written("7", 164, 170, 16, TEXT)),
        in_frame(17, "print\tline='1 turned 700'"),
        in_frame(17, written("7", 192, 170, 16, TEXT)),
    };
    const play how = dial_play(script, COUNT(script), 20, shows, COUNT(shows));
    LUDO_CHECK(never_does("dial.ludo", how, "frame 13, print"));
    LUDO_CHECK(never_does("dial.ludo", how, in_frame(17, outlined(156, 163, 88, 30, 1, ACCENT))));
}

/* A second press that comes later, or on the other dial, begins a drag as the first did. */
static void check_two_clicks_are_no_double_click(void) {
    static const held late[] = {CLICK(200, 100), WAIT(17), CLICK(200, 100)};
    static const held elsewhere[] = {CLICK(100, 100), CLICK(200, 100)};
    const char *const shown_late[] = {in_frame(20, "print\tline='1 begun 400'")};
    const char *const shown_elsewhere[] = {in_frame(3, "print\tline='1 begun 400'")};
    play how = dial_play(late, COUNT(late), 22, shown_late, 1);
    LUDO_CHECK(plays_file("dial.ludo", &how));
    how = dial_play(elsewhere, COUNT(elsewhere), 5, shown_elsewhere, 1);
    LUDO_CHECK(plays_file("dial.ludo", &how));
}

/* Letters, and a number that is too large, as they are typed; no number at all, at Enter. */
static void check_a_number_out_of_range_is_refused(void) {
    static const held script[] = {
        CLICK(100, 100), CLICK(100, 100), TYPE("-"), TYPE("1x0"), TYPE("1"), KEYS(enter),
    };
    static const ludo_key backspace[] = {LUDO_KEY_BACKSPACE};
    static const held none[] = {CLICK(100, 100), CLICK(100, 100), KEYS(backspace), KEYS(enter),
                                KEYS(escape)};
    const char *const shows[] = {
        in_frame(5, "fill_text\ttarget=3\ttext='a whole number from 0 to 100'"),
        in_frame(5, written("50", 64, 170, 16, BACK)),
        in_frame(6, written("10", 64, 170, 16, TEXT)),
        in_frame(7, written("10", 64, 170, 16, TEXT)) /* and not 101 */,
        in_frame(7, "fill_text\ttarget=3\ttext='a whole number from 0 to 100'"),
        in_frame(8, "print\tline='0 turned 1000'"),
    };
    const char *const stays[] = {
        in_frame(7, "fill_text\ttarget=3\ttext='a whole number from 0 to 100'"),
        in_frame(8, outlined(56, 163, 88, 30, 1, ACCENT)),
        in_frame(9, written("50", 84, 170, 16, TEXT)),
    };
    play how = dial_play(script, COUNT(script), 10, shows, COUNT(shows));
    LUDO_CHECK(plays_file("dial.ludo", &how));
    how = dial_play(none, COUNT(none), 11, stays, COUNT(stays));
    LUDO_CHECK(never_does("dial.ludo", how, "turned"));
}

/* Entering the number that a dial shows leaves what is between two whole ones. */
static void check_the_same_number_changes_nothing(void) {
    static const held script[] = {WHEEL_WITH(control, 100, 100, 1), CLICK(100, 100),
                                  CLICK(100, 100), KEYS(enter), CLICK(100, 100)};
    const char *const shows[] = {
        in_frame(1, "print\tline='0 turned 5020'"),
        in_frame(4, written("50", 64, 170, 16, BACK)),
        in_frame(8, "print\tline='0 begun 5020'"),
    };
    const play how = dial_play(script, COUNT(script), 10, shows, COUNT(shows));
    LUDO_CHECK(plays_file("dial.ludo", &how));
}

/* A press on another dial closes the field and turns that one. */
static void check_a_field_is_left_for_another_dial(void) {
    static const held script[] = {CLICK(200, 100), CLICK(200, 100), TYPE("7"), PRESS(100, 100),
                                  DRAG(100, 100, 15), LET_GO(100, 100)};
    const char *const shows[] = {
        in_frame(6, "print\tline='0 begun 5000'"),
        in_frame(7, "print\tline='0 turned 6000'"),
        in_frame(6, written("4", 192, 170, 16, TEXT)),
    };
    const play how = dial_play(script, COUNT(script), 9, shows, COUNT(shows));
    LUDO_CHECK(never_does("dial.ludo", how, "line='1 turned"));
}

/* The tab gives a drag up while the button is still down. */
static void check_a_dial_can_be_let_go(void) {
    static const held script[] = {PRESS(100, 100), DRAG(100, 100, 15),
                                  DRAG_WITH(letter_z, 100, 100, 15), DRAG(100, 100, 15),
                                  LET_GO(100, 100)};
    const char *const shows[] = {in_frame(3, "print\tline='0 turned 7000'"),
                                 in_frame(4, "release_pointer_lock")};
    const play how = dial_play(script, COUNT(script), 7, shows, COUNT(shows));
    LUDO_CHECK(never_does("dial.ludo", how, "frame 4, print"));
    LUDO_CHECK(never_does("dial.ludo", how, "ended"));
}

/* At half its sweep a dial points up, and its ring is filled as far. Round numbers beside it. */
static void check_how_a_dial_looks(void) {
    static const held script[] = {POINT(0, 0)};
    const char *const shows[] = {
        line_drawn(100, 100, 100, 78, 3, 0xff0000),
        "fill_ellipse\ttarget=3\tposition.x=76 ",
        written("many", 68, 144, 16, 0xff0000),
        written("50", 84, 170, 16, TEXT),
        written("few", 176, 144, 16, 0x00ff00),
        written("4", 192, 170, 16, TEXT),
    };
    const play how = dial_play(script, COUNT(script), 1, shows, COUNT(shows));
    LUDO_CHECK(plays_file("dial.ludo", &how));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_colours_maths();
    check_a_drag_turns_a_dial();
    check_a_dial_has_two_ends();
    check_control_is_fine_and_shift_snaps();
    check_the_wheel_turns_a_dial();
    check_a_right_click_asks_for_a_reset();
    check_a_double_click_opens_a_field();
    check_two_clicks_are_no_double_click();
    check_a_number_out_of_range_is_refused();
    check_the_same_number_changes_nothing();
    check_a_field_is_left_for_another_dial();
    check_a_dial_can_be_let_go();
    check_how_a_dial_looks();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
