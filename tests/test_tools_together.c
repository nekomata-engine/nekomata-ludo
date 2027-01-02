/* The parts of the Palette tab beside each other: what is done to one is not heard by another, and
   what the dials remember belongs to the slot that is selected. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

enum { TEXT = 0xd4d4d4, ACCENT = 0x569cd6 };

static const ludo_key enter[] = {LUDO_KEY_ENTER};
static const ludo_key shift[] = {LUDO_KEY_LEFT_SHIFT};
static const ludo_key letter_l[] = {LUDO_KEY_L};
static const ludo_key undo[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};
static const ludo_key alt_right[] = {LUDO_KEY_LEFT_ALT, LUDO_KEY_RIGHT};

/* Places on the tab: Rooftops' first two swatches, the first dial and the second, and the corner of
   the cat, which is dark blue, in the picture as painted and in the other. */
#define BLACK 60, 200
#define DARK_BLUE 200, 200
#define DIAL 934, 402
#define SATURATION 1024, 402
#define EAR 598, 164
#define EAR_AFTER 742, 164
#define HEX 960, 310
#define NAME 1000, 153
#define DELETE 1190, 580
#define INSERT 1070, 580
#define NEXT_SPRITE 840, 310
#define GREYSCALE 700, 370
#define RED 100, 390
#define ADD_COLOUR 640, 524
/* A hand of tools_play.h at one of these. */
#define ON(hand, ...) hand(__VA_ARGS__)

#define THE_CAT {.path = "cat.png", .text = ROOFTOPS_CAT}
#define HEX_IS_OPEN outlined(950, 298, 120, 30, 1, ACCENT)
#define NAME_IS_OPEN outlined(884, 145, 366, 18, 1, ACCENT)
#define NUMBER_IS_OPEN outlined(890, 465, 88, 30, 1, ACCENT)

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

/* ---- One hand does one thing ------------------------------------------------------------- */

/* From a dial's number to the hex value and to the name: what is typed then goes there alone. */
static void check_one_field_is_open_at_a_time(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held to_hex[] = {ON(CLICK, DARK_BLUE), ON(CLICK, DIAL), ON(CLICK, DIAL),
                                  ON(CLICK, HEX),       TYPE("111111"),  KEYS(enter)};
    static const held to_name[] = {ON(CLICK, DARK_BLUE), ON(CLICK, DIAL), ON(CLICK, DIAL),
                                   ON(CLICK, NAME),      TYPE("d1"),      KEYS(enter)};
    const char *const hex[] = {in_frame(6, NUMBER_IS_OPEN), in_frame(7, HEX_IS_OPEN)};
    const char *const name[] = {in_frame(6, NUMBER_IS_OPEN), in_frame(7, NAME_IS_OPEN)};
    play how = tab_play(to_hex, COUNT(to_hex), 11, folder, COUNT(folder), hex, COUNT(hex));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(7, NUMBER_IS_OPEN)));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(11, NUMBER_IS_OPEN)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.palette, "painted = 0x1d2b53, colour = 0x111111") != NULL);
    how = tab_play(to_name, COUNT(to_name), 11, folder, COUNT(folder), name, COUNT(name));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(7, NUMBER_IS_OPEN)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.palette, "\"d1\"") != NULL);
}

/* A press on a pixel closes the field, whose number is not entered, and selects the pixel's slot.
 */
static void check_a_pixel_is_picked_while_a_number_is_typed(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, THE_CAT};
    static const held script[] = {ON(CLICK, DIAL), ON(CLICK, DIAL), TYPE("12"),
                                  ON(CLICK, EAR),  TYPE("34"),      KEYS(enter)};
    const char *const shows[] = {
        in_frame(5, NUMBER_IS_OPEN),
        in_frame(6, written("slot 2 of 10", 890, 126, 16, TEXT)),
    };
    const play how =
        tab_play(script, COUNT(script), 10, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(6, NUMBER_IS_OPEN)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* A swatch is dragged over a dial, where the wheel turns too, a pixel and the fields, and let go on
   an arrow of the preview. */
static void check_a_slots_drag_is_heard_by_nothing_else(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, THE_CAT};
    static const held script[] = {
        WAIT(1),
        ON(PRESS, BLACK),
        {.frames = 1,
         .pointer = {.position = {DIAL},
                     .over = true,
                     .scroll = {0, -5},
                     .down = 1u << LUDO_POINTER_LEFT}},
        {.frames = 1,
         .pointer = {.position = {SATURATION},
                     .over = true,
                     .down = 1u << LUDO_POINTER_LEFT | 1u << LUDO_POINTER_RIGHT}},
        ON(PRESS, EAR),
        ON(PRESS, HEX),
        ON(PRESS, NAME),
        ON(POINT, NEXT_SPRITE),
        WAIT(1),
    };
    const char *const shows[] = {
        in_frame(7, written("slot 1 of 10", 890, 126, 16, TEXT)),
        in_frame(9, written("slot 1 of 10", 890, 126, 16, TEXT)),
        in_frame(9, written("sprite 1", 666, 307, 16, TEXT)),
    };
    const play how = tab_play(script, COUNT(script), 9, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, HEX_IS_OPEN));
    LUDO_CHECK(never_does("tools.ludo", how, NAME_IS_OPEN));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* Shift and a click on a swatch close an open field, whose text is not entered, and make the ramp.
   What is typed after that is nobody's, and L is greyscale again. */
static void check_a_ramp_is_made_while_a_field_is_open(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held to_hex[] = {ON(CLICK, HEX), TYPE("12"),  CLICK_WITH(shift, 100, 390),
                                  TYPE("34"),     KEYS(enter), KEYS(letter_l)};
    static const held to_name[] = {ON(CLICK, NAME), TYPE("x"),   CLICK_WITH(shift, 100, 390),
                                   TYPE("y"),       KEYS(enter), KEYS(letter_l)};
    /* black, a ramp of three, and red, which is grey at the end */
    const char *const shows[] = {
        in_frame(4, written("slot 1 of 10", 890, 126, 16, TEXT)),
        in_frame(8, filled(42, 312, 121, 151, 0xff004d)),
        in_frame(9, filled(42, 312, 121, 151, 0x8a8a8a)),
    };
    play how = tab_play(to_hex, COUNT(to_hex), 9, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(4, HEX_IS_OPEN)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.palette,
                      "\"black\",                           colour = 0x000000") != NULL);
    LUDO_CHECK(strstr(left_behind.palette, "painted = 0x1d2b53, colour = 0x1d2b53") == NULL);
    how = tab_play(to_name, COUNT(to_name), 9, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(4, NAME_IS_OPEN)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.palette, "\"black\"") != NULL);
}

/* L in the middle of a slot's drag changes the view and not the drag, which ends on the button for
   it without pressing it. */
static void check_greyscale_during_a_drag(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {
        ON(CLICK, BLACK),
        ON(PRESS, RED),
        {.frames = 1,
         .keys = letter_l,
         .key_count = COUNT(letter_l),
         .pointer = {ON(AT, DARK_BLUE), .down = 1u << LUDO_POINTER_LEFT}},
        ON(PRESS, GREYSCALE),
        ON(POINT, GREYSCALE),
        WAIT(1),
    };
    const char *const shows[] = {
        in_frame(4, filled(42, 312, 121, 151, 0x8a8a8a)),
        in_frame(4, outlined(175, 136, 122, 150, 5, ACCENT)), /* it would land here */
        in_frame(7, filled(42, 312, 121, 151, 0x8a8a8a)),
    };
    const play how = tab_play(script, COUNT(script), 7, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
}

/* As where the pointer could not be kept in its place: it goes over a pixel and a swatch, and is
   let go on Delete. The picture with the palette follows the drag all the while. */
static void check_a_dials_drag_is_heard_by_nothing_else(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, THE_CAT};
    static const held script[] = {
        ON(CLICK, DARK_BLUE), CLICK(1130, 310),       ON(PRESS, DIAL),   DRAG(598, 164, 30),
        ON(DRAG, BLACK, 30),  ON(DRAG, 1190, 580, 0), ON(POINT, DELETE), WAIT(1),
    };
    const char *const shows[] = {
        in_frame(6, filled(175, 136, 122, 150, 0x502b53)),
        in_frame(7, filled(175, 136, 122, 150, 0x832b53)),
        in_frame(10, written("slot 2 of 10", 890, 126, 16, TEXT)),
    };
    play how = tab_play(script, COUNT(script), 6, folder, COUNT(folder), shows, 1);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(pixel_at(EAR) == 0x1d2b53 && pixel_at(EAR_AFTER) == 0x502b53);
    how = tab_play(script, COUNT(script), 10, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.palette, "painted = 0x1d2b53, colour = 0x832b53") != NULL);
}

/* The colour that is off the palette is added once, and what was typed is not entered. */
static void check_a_colour_is_added_while_a_field_is_open(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, {.path = "a.png", .text = PICTURE "x\n"}};
    static const held script[] = {ON(CLICK, HEX), TYPE("111111"), ON(CLICK, ADD_COLOUR),
                                  TYPE("222222"), KEYS(enter)};
    const char *const shows[] = {in_frame(2, HEX_IS_OPEN),
                                 in_frame(5, written("slot 11 of 11", 890, 126, 16, TEXT))};
    const play how = tab_play(script, COUNT(script), 8, folder, COUNT(folder), shows, 2);
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(5, HEX_IS_OPEN)));
    LUDO_CHECK(left_behind.writes == 1 && strstr(left_behind.palette, "111111") == NULL);
    LUDO_CHECK(strstr(left_behind.palette, "painted = 0x00aa33, colour = 0x00aa33") != NULL);
}

/* A swatch that is let go on the button adds nothing, and neither does a press that began
 * elsewhere. */
static void check_a_slots_drag_adds_no_colour(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, {.path = "a.png", .text = PICTURE "x\n"}};
    static const held script[] = {ON(PRESS, BLACK), ON(PRESS, ADD_COLOUR), ON(POINT, ADD_COLOUR),
                                  PRESS(700, 680),  ON(POINT, ADD_COLOUR), WAIT(1)};
    const play how = tab_play(script, COUNT(script), 6, folder, COUNT(folder), NULL, 0);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
}

/* ---- What the dials remember ---------------------------------------------------------------- */

/* The hue, as the first dial says it. */
static const char *hue_is(const char *number) {
    return written(number, 934 - 8 * (float)strlen(number), 472, 16, TEXT);
}

#define SELECTED(name) written(name, 890, 150, 8, TEXT)

/* Blue, turned to white by its saturation in frame 1, still has its hue. A white one beside it has
   none. */
static const file_change blue_and_white[] = {
    {.path = "palette.ludo",
     .text = "use \"nekomata\"\npub const SLOTS: [2]nekomata.PaletteSlot = {\n"
             "  { name = \"sky\", colour = 0x0000ff },\n  { name = \"snow\", colour = 0xffffff "
             "},\n}\n"},
    THE_LIBRARY};
#define TURN_WHITE ON(WHEEL, SATURATION, -50)

/* It goes with the slot, to its new place and back, and to another name. */
static void check_a_hue_goes_with_its_slot(void) {
    static const held script[] = {TURN_WHITE,    KEYS(alt_right), KEYS(undo), ON(CLICK, NAME),
                                  TYPE("cloud"), KEYS(enter),     KEYS(undo)};
    const char *const shows[] = {
        in_frame(1, hue_is("240")),  in_frame(3, written("slot 2 of 2", 890, 126, 16, TEXT)),
        in_frame(3, hue_is("240")),  in_frame(5, written("slot 1 of 2", 890, 126, 16, TEXT)),
        in_frame(5, hue_is("240")),  in_frame(10, SELECTED("cloud")),
        in_frame(10, hue_is("240")), in_frame(12, SELECTED("sky")),
        in_frame(12, hue_is("240")),
    };
    const play how = tab_play(script, COUNT(script), 12, blue_and_white, 2, shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
}

/* The white one that takes the place of a deleted one, and a new one of the same colour, have no
   hue. Nor has the slot that undo selects: it was left. */
static void check_no_slot_gets_the_hue_of_another(void) {
    static const held deleted[] = {TURN_WHITE, ON(CLICK, DELETE), WAIT(1), KEYS(undo)};
    static const held inserted[] = {TURN_WHITE, ON(CLICK, INSERT), WAIT(1), KEYS(undo)};
    const char *const after_delete[] = {
        in_frame(1, hue_is("240")), in_frame(3, SELECTED("snow")), in_frame(3, hue_is("0")),
        in_frame(4, hue_is("0")),   in_frame(6, SELECTED("sky")),  in_frame(6, hue_is("0")),
    };
    const char *const after_insert[] = {
        in_frame(1, hue_is("240")), in_frame(3, SELECTED("colour_2")), in_frame(3, hue_is("0")),
        in_frame(4, hue_is("0")),   in_frame(6, SELECTED("sky")),      in_frame(6, hue_is("0")),
    };
    play how =
        tab_play(deleted, COUNT(deleted), 6, blue_and_white, 2, after_delete, COUNT(after_delete));
    LUDO_CHECK(plays(&how));
    how = tab_play(inserted, COUNT(inserted), 6, blue_and_white, 2, after_insert,
                   COUNT(after_insert));
    LUDO_CHECK(plays(&how));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_one_field_is_open_at_a_time();
    check_a_pixel_is_picked_while_a_number_is_typed();
    check_a_slots_drag_is_heard_by_nothing_else();
    check_a_dials_drag_is_heard_by_nothing_else();
    check_a_ramp_is_made_while_a_field_is_open();
    check_greyscale_during_a_drag();
    check_a_colour_is_added_while_a_field_is_open();
    check_a_slots_drag_adds_no_colour();
    check_a_hue_goes_with_its_slot();
    check_no_slot_gets_the_hue_of_another();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
