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
        in_frame(1, "print\tline='0 begun 5000'"), in_frame(3, "print\tline='0 turned 6000'"),
        in_frame(3, "request_pointer_lock"),       in_frame(4, "print\tline='0 turned 4000'"),
        in_frame(5, "print\tline='0 ended 4000'"), in_frame(5, "release_pointer_lock"),
    };
    const play how = dial_play(script, COUNT(script), 7, shows, COUNT(shows));
    static const char *const never[] = {"frame 1, request", "frame 2, print",   "frame 2, request",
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
    static const held script[] = {CLICK(200, 100), CLICK(200, 100),    TYPE("7"),
                                  PRESS(100, 100), DRAG(100, 100, 15), LET_GO(100, 100)};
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
        line_drawn(100, 100, 100, 78, 3, 0xff0000), "fill_ellipse\ttarget=3\tposition.x=76 ",
        written("many", 68, 144, 16, 0xff0000),     written("50", 84, 170, 16, TEXT),
        written("few", 176, 144, 16, 0x00ff00),     written("4", 192, 170, 16, TEXT),
    };
    const play how = dial_play(script, COUNT(script), 1, shows, COUNT(shows));
    LUDO_CHECK(plays_file("dial.ludo", &how));
}

/* ---- The four of the Palette tab ---------------------------------------------------------- */

enum { MUTED = 0x9c9c9c, DANGER = 0xe06c6c, SURFACE = 0x2a2a2a };
enum { DARK_BLUE = 0x1d2b53, RED_DIAL = 0xe84848, HUE_DIAL = 0xb870e8 };

static const ludo_key undo[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};

/* Where the dials are. */
enum { FIRST = 934, SECOND = 1024, THIRD = 1114, LIGHT = 1204, DOWN = 402 };
/* Two frames, and Rooftops' slots. */
#define SELECT_DARK_BLUE CLICK(200, 200)
#define SELECT_RED CLICK(60, 400)
#define SELECT_ORANGE CLICK(200, 400)
#define TO_RGB CLICK(1130, 310)
#define TO_HSV CLICK(1210, 310)
#define RESET CLICK(1000, 530)

/* The colour of the selected slot, in the box beside the swatches. */
static const char *colour_is(uint32_t colour) { return filled(890, 164, 170, 90, colour); }

/* What the dial at `place`, from 0, says below it. */
static const char *says(int place, const char *number) {
    const float middle = 934 + 90 * (float)place;
    return written(number, middle - 8 * (float)strlen(number), 472, 16, TEXT);
}

/* A palette of `count` slots and the library. `rest` goes on from the first one's name. */
#define SLOTS(count, rest)                                                                         \
    {{.path = "palette.ludo",                                                                      \
      .text = "use \"nekomata\"\npub const SLOTS: [" count "]nekomata.PaletteSlot = {\n"           \
              "  { name = \"sky\", " rest " },\n}\n"},                                             \
     THE_LIBRARY}
#define ONE_SLOT(rest) SLOTS("1", rest)

static play tab_play(const held *script, size_t script_count, unsigned frames,
                     const file_change *folder, const char *const *shows, size_t show_count) {
    return (play){.frames = frames,
                  .script = script,
                  .script_count = script_count,
                  .changes = folder,
                  .change_count = 2,
                  .shows = shows,
                  .show_count = show_count};
}

/* nekomata's manual has 97 and 45. */
static void check_the_dials_show_the_colour(void) {
    static const file_change yellow[] = ONE_SLOT("colour = 0xffff00");
    static const file_change blue[] = ONE_SLOT("colour = 0x0000ff");
    static const held script[] = {WAIT(1), TO_RGB, TO_HSV};
    const char *const of_yellow[] = {
        in_frame(1, filled(1172, 298, 76, 30, ACCENT)),
        in_frame(1, filled(1094, 298, 76, 30, SURFACE)),
        in_frame(1, written("H", 926, 446, 16, HUE_DIAL)),
        in_frame(1, says(0, "60")),
        in_frame(1, says(1, "100")),
        in_frame(1, says(2, "100")),
        in_frame(1, says(3, "97")),
        in_frame(3, filled(1094, 298, 76, 30, ACCENT)),
        in_frame(3, written("R", 926, 446, 16, RED_DIAL)),
        in_frame(3, says(0, "255")),
        in_frame(3, says(1, "255")),
        in_frame(3, says(2, "0")),
        in_frame(3, says(3, "97")),
        in_frame(5, says(0, "60")),
    };
    const char *const of_blue[] = {in_frame(1, says(0, "240")), in_frame(1, says(3, "45"))};
    play how = tab_play(script, COUNT(script), 6, yellow, of_yellow, COUNT(of_yellow));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0); /* through RGB and back */
    how = tab_play(script, COUNT(script), 6, blue, of_blue, COUNT(of_blue));
    LUDO_CHECK(plays(&how));
}

/* The swatch follows each movement. It is written once, when the button is let go, and is undone as
   one. */
static void check_a_drag_is_one_change(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {
        SELECT_DARK_BLUE,
        TO_RGB,
        PRESS(FIRST, DOWN),
        DRAG(FIRST, DOWN, 30), /* 29 + 51, in 6 */
        DRAG(FIRST, DOWN, 30),
        LET_GO(FIRST, DOWN), /* in 8 */
        WAIT(1),
        KEYS(undo), /* in 10 */
    };
    const char *const shows[] = {
        in_frame(6, filled(175, 136, 122, 150, 0x502b53)),
        in_frame(6, colour_is(0x502b53)),
        in_frame(7, filled(175, 136, 122, 150, 0x832b53)),
        in_frame(7, says(0, "131")),
        in_frame(8, "write_file\tfolder=1\tpath='palette.ludo'"),
        in_frame(10, filled(175, 136, 122, 150, DARK_BLUE)),
    };
    play how = tab_play(script, COUNT(script), 9, folder, shows, COUNT(shows) - 1);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.palette, "painted = 0x1d2b53, colour = 0x832b53") != NULL);
    how = tab_play(script, COUNT(script), 12, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* Each of the seven, by the wheel, which is a change for each notch. */
static void check_every_dial_has_its_part(void) {
    static const file_change folder[] = ONE_SLOT("colour = 0x804040");
    static const held script[] = {
        WHEEL(FIRST, DOWN, 1),  KEYS(undo), /* 7 degrees */
        WHEEL(SECOND, DOWN, 5), KEYS(undo), /* 50 and 10 */
        WHEEL(THIRD, DOWN, 5),  KEYS(undo), /* 50 and 10 */
        WHEEL(LIGHT, DOWN, 50), KEYS(undo), TO_RGB, WHEEL(FIRST, DOWN, 10), WHEEL(SECOND, DOWN, 10),
        WHEEL(THIRD, DOWN, 10),
    };
    const char *const shows[] = {
        in_frame(1, colour_is(0x804840)),  in_frame(2, colour_is(0x804040)),
        in_frame(4, colour_is(0x803333)),  in_frame(7, colour_is(0x9a4d4d)),
        in_frame(10, colour_is(0xffffff)), in_frame(15, colour_is(0xb34040)),
        in_frame(16, colour_is(0xb37340)), in_frame(17, colour_is(0xb37373)),
    };
    const play how = tab_play(script, COUNT(script), 18, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 11);
}

/* In one drag, and in two, which are two steps. Another slot in between makes the dials forget, and
   a colour that lost its hue stays without. */
static void check_an_end_and_back_brings_the_hue_back(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held saturation[] = {SELECT_RED, PRESS(SECOND, DOWN), DRAG(SECOND, DOWN, -150),
                                      DRAG(SECOND, DOWN, 150), LET_GO(SECOND, DOWN)};
    static const held value[] = {SELECT_RED, PRESS(THIRD, DOWN), DRAG(THIRD, DOWN, -150),
                                 DRAG(THIRD, DOWN, 150), LET_GO(THIRD, DOWN)};
    const char *const grey[] = {in_frame(4, colour_is(0xffffff)), in_frame(4, says(0, "342")),
                                in_frame(5, colour_is(0xff004d))};
    const char *const black[] = {in_frame(4, colour_is(0x000000)), in_frame(4, says(0, "342")),
                                 in_frame(4, says(1, "100")), in_frame(5, colour_is(0xff004d))};
    play how = tab_play(saturation, COUNT(saturation), 7, folder, grey, COUNT(grey));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0); /* it ended where it began */
    how = tab_play(value, COUNT(value), 7, folder, black, COUNT(black));
    LUDO_CHECK(plays(&how));

    static const held lightness[] = {
        SELECT_RED,
        PRESS(LIGHT, DOWN),
        DRAG(LIGHT, DOWN, 150),
        LET_GO(LIGHT, DOWN),     /* 3 to 5 */
        WHEEL(LIGHT, DOWN, -50), /* to black */
        WAIT(20),
        CLICK(LIGHT, DOWN),
        CLICK(LIGHT, DOWN),
        TYPE("85"),
        KEYS(enter), /* 27 to 32 */
    };
    const char *const light[] = {
        in_frame(4, colour_is(0xffffff)), in_frame(4, says(0, "342")),
        in_frame(4, says(3, "100")),      in_frame(6, colour_is(0x000000)),
        in_frame(6, says(0, "342")),      in_frame(32, colour_is(0xffb9ba)),
        in_frame(32, says(3, "85")),
    };
    how = tab_play(lightness, COUNT(lightness), 33, folder, light, COUNT(light));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 3);

    static const held away[] = {
        SELECT_RED, WHEEL(SECOND, DOWN, -50), SELECT_ORANGE, SELECT_RED, WHEEL(SECOND, DOWN, 50),
    };
    const char *const forgotten[] = {in_frame(3, says(0, "342")), in_frame(6, says(0, "0")),
                                     in_frame(8, colour_is(0xff0000))};
    how = tab_play(away, COUNT(away), 9, folder, forgotten, COUNT(forgotten));
    LUDO_CHECK(plays(&how));
}

/* Nor does what was remembered for one slot go over to another that has the same colour. */
static void check_what_is_remembered_is_the_slots_own(void) {
    static const file_change folder[] =
        SLOTS("2", "colour = 0x0000ff }, { name = \"snow\", colour = 0xffffff");
    static const held script[] = {WHEEL(SECOND, DOWN, -50), CLICK(200, 200)};
    const char *const shows[] = {in_frame(1, colour_is(0xffffff)), in_frame(1, says(0, "240")),
                                 in_frame(3, written("snow", 890, 150, 8, TEXT)),
                                 in_frame(3, says(0, "0"))};
    const play how = tab_play(script, COUNT(script), 3, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
}

/* This red has a hue of 359.8. */
static void check_no_hue_is_360(void) {
    static const file_change folder[] = ONE_SLOT("colour = 0xff0001");
    const char *const shows[] = {says(0, "359")};
    const play how = tab_play(NULL, 0, 1, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
}

/* The number is a whole change. What is refused says so where the hex field does. */
static void check_a_number_can_be_typed(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {SELECT_RED, CLICK(FIRST, DOWN), CLICK(FIRST, DOWN), TYPE("360"),
                                  WAIT(1),    KEYS(undo),         TYPE("0"),          KEYS(enter)};
    const char *const shows[] = {
        in_frame(5, outlined(890, 465, 88, 30, 1, ACCENT)),
        in_frame(7, written("36", 898, 472, 16, TEXT)),
        in_frame(7, written("a whole number from 0 to 359", 890, 334, 8, DANGER)),
    };
    play how = tab_play(script, COUNT(script), 11, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
    static const held green[] = {SELECT_RED, CLICK(FIRST, DOWN), CLICK(FIRST, DOWN), TYPE("120"),
                                 KEYS(enter)};
    const char *const is_green[] = {in_frame(8, colour_is(0x00ff00))};
    how = tab_play(green, COUNT(green), 10, folder, is_green, 1);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1);
}

/* The right button takes the painted colour's value for one dial, and the one below them all of it.
   Each is a change. */
static void check_a_slot_goes_back_to_its_painted_colour(void) {
    static const file_change folder[] = ONE_SLOT("painted = 0x102030, colour = 0x8090a0");
    static const held one_dial[] = {TO_RGB, RIGHT_CLICK(SECOND, DOWN), RESET, KEYS(undo),
                                    KEYS(undo)};
    const char *const shows[] = {
        in_frame(2, written("Reset to painted", 892, 524, 16, TEXT)),
        in_frame(3, colour_is(0x8020a0)),
        in_frame(6, colour_is(0x102030)),
        in_frame(6, written("Reset to painted", 892, 524, 16, MUTED)),
        in_frame(7, colour_is(0x8020a0)),
        in_frame(9, colour_is(0x8090a0)),
    };
    const play how = tab_play(one_dial, COUNT(one_dial), 11, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 4);
}

static void check_a_slot_without_a_painted_colour_has_no_reset(void) {
    static const file_change folder[] = ONE_SLOT("colour = 0x8090a0");
    static const held script[] = {RIGHT_CLICK(SECOND, DOWN), RESET, WAIT(1)};
    const char *const shows[] = {in_frame(3, written("Reset to painted", 892, 524, 16, MUTED)),
                                 in_frame(3, filled(890, 514, 260, 36, SURFACE)),
                                 in_frame(5, colour_is(0x8090a0))};
    const play how = tab_play(script, COUNT(script), 6, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
}

/* The drag goes on, with the button, but turns nothing more: what was undone stays so. */
static void check_undo_ends_a_drag(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {SELECT_RED,
                                  PRESS(LIGHT, DOWN),
                                  DRAG(LIGHT, DOWN, 30),
                                  DRAG_WITH(undo, LIGHT, DOWN, 0),
                                  DRAG(LIGHT, DOWN, 30),
                                  LET_GO(LIGHT, DOWN)};
    const char *const shows[] = {in_frame(5, colour_is(0xff004d)), in_frame(6, colour_is(0xff004d)),
                                 in_frame(8, colour_is(0xff004d))};
    const play how = tab_play(script, COUNT(script), 8, folder, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
}

/* A drag, the wheel, a double click and the right button: nothing turns, no field opens, and it
   says why. */
static void check_a_read_only_palette_turns_no_dial(void) {
    static const file_change folder[] =
        ONE_SLOT("painted = 0x102030, colour = 0x8090a0 }, { mine = 1");
    static const held script[] = {PRESS(LIGHT, DOWN),
                                  DRAG(LIGHT, DOWN, 30),
                                  LET_GO(LIGHT, DOWN),
                                  CLICK(LIGHT, DOWN),
                                  CLICK(LIGHT, DOWN),
                                  WHEEL(LIGHT, DOWN, 5),
                                  RIGHT_CLICK(SECOND, DOWN),
                                  RESET,
                                  WAIT(1)};
    const char *const shows[] = {
        in_frame(1, written("palette.ludo is read-only. Nothing can be", 850, 654, 8, TEXT)),
        in_frame(13, colour_is(0x8090a0))};
    const play how = tab_play(script, COUNT(script), 13, folder, shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, outlined(1160, 465, 88, 30, 1, ACCENT)));
    LUDO_CHECK(never_does("tools.ludo", how, "request_pointer_lock"));
    LUDO_CHECK(left_behind.writes == 0);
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
    check_the_dials_show_the_colour();
    check_a_drag_is_one_change();
    check_every_dial_has_its_part();
    check_an_end_and_back_brings_the_hue_back();
    check_what_is_remembered_is_the_slots_own();
    check_no_hue_is_360();
    check_a_number_can_be_typed();
    check_a_slot_goes_back_to_its_painted_colour();
    check_a_slot_without_a_painted_colour_has_no_reset();
    check_undo_ends_a_drag();
    check_a_read_only_palette_turns_no_dial();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
