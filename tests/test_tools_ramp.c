/* Colour ramps, which Shift and a click on a swatch make, and the palette in grey. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

enum { BACK = 0x1e1e1e, TEXT = 0xd4d4d4, SURFACE = 0x2a2a2a, ACCENT = 0x569cd6 };

static const ludo_key shift[] = {LUDO_KEY_LEFT_SHIFT};
static const ludo_key right_shift[] = {LUDO_KEY_RIGHT_SHIFT};
static const ludo_key letter_l[] = {LUDO_KEY_L};
static const ludo_key control_l[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_L};
static const ludo_key enter[] = {LUDO_KEY_ENTER};
static const ludo_key undo[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};

/* Places on the swatches of Rooftops, four to a row. Three slots are between the first two here. */
#define DARK_PURPLE 370, 200
#define YELLOW 370, 390
#define INDIGO 500, 390
#define RED 100, 390
#define GREYSCALE 700, 370
#define HEX 960, 310
#define NAME 1000, 153
#define DIAL 934, 402
/* A hand of tools_play.h at one of these. */
#define ON(hand, ...) hand(__VA_ARGS__)
#define SHIFT_CLICK(...) CLICK_WITH(shift, __VA_ARGS__)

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

/* ---- Ramps ------------------------------------------------------------------------------- */

/* Rooftops with a ramp from dark_purple to yellow. Its colours are worked out apart from the tools,
   from OKLab's published numbers. */
static const char *with_ramp(void) {
    static const struct {
        const char *name;
        const char *colour;
    } slots[] = {{"\"white\"", "9f5959"}, {"\"red\"", "c08957"}, {"\"orange\"", "e0ba4c"}};
    static char text[8192];
    (void)snprintf(text, sizeof text, "%s", rooftops());
    for (size_t i = 0; i < COUNT(slots); i++) {
        char *at = strstr(text, slots[i].name);
        at = at == NULL ? NULL : strstr(at, " colour = 0x");
        LUDO_CHECK(at != NULL);
        if (at != NULL) {
            memcpy(at + strlen(" colour = 0x"), slots[i].colour, 6);
        }
    }
    return text;
}

/* From `script`, whose last click is with Shift at its frames 3 and 4. The slot that was selected
   stays so, and Ctrl+Z takes the whole ramp back. */
static void check_ramp(const held *script, size_t count, const char *selected) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    const char *const shows[] = {
        in_frame(3, filled(442, 136, 122, 150, 0x9f5959)),
        in_frame(3, filled(42, 312, 121, 151, 0xc08957)),
        in_frame(3, filled(133, 312, 30, 151, 0xff004d)), /* the painted colour */
        in_frame(3, filled(175, 312, 122, 151, 0xe0ba4c)),
        in_frame(4, written(selected, 890, 126, 16, TEXT)),
    };
    play how = tab_play(script, count - 2, 4, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1 && strcmp(left_behind.palette, with_ramp()) == 0);
    how.script_count = count;
    how.frames = 6;
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, rooftops()) == 0);
}

static void check_shift_and_a_click_make_a_ramp(void) {
    static const held down[] = {ON(CLICK, DARK_PURPLE), ON(SHIFT_CLICK, YELLOW), KEYS(undo)};
    static const held up[] = {ON(CLICK, YELLOW), CLICK_WITH(right_shift, 370, 200), KEYS(undo)};
    check_ramp(down, COUNT(down), "slot 3 of 10");
    check_ramp(up, COUNT(up), "slot 7 of 10");
}

/* On the neighbour it says so, and nothing is selected, changed or moved, also when the mouse goes
   on to another swatch before it lets go. */
static void check_a_ramp_needs_a_slot_between(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {ON(CLICK, YELLOW),
                                  {.frames = 1,
                                   .keys = shift,
                                   .key_count = COUNT(shift),
                                   .pointer = {ON(AT, INDIGO), .down = 1u << LUDO_POINTER_LEFT}},
                                  ON(PRESS, DARK_PURPLE),
                                  ON(POINT, DARK_PURPLE),
                                  WAIT(1)};
    const char *const shows[] = {
        in_frame(3, written("There is no slot between the two for a ramp.", 850, 654, 8, TEXT)),
        in_frame(3, written("Insert one there first.", 850, 666, 8, TEXT)),
        in_frame(6, written("slot 7 of 10", 890, 126, 16, TEXT)),
    };
    const play how = tab_play(script, COUNT(script), 6, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0);
}

/* On the selected slot itself, Shift changes nothing and there is nothing to say. */
static void check_a_ramp_needs_another_slot(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {ON(CLICK, YELLOW), ON(SHIFT_CLICK, YELLOW), WAIT(1)};
    const char *const shows[] = {in_frame(5, written("slot 7 of 10", 890, 126, 16, TEXT))};
    const play how = tab_play(script, COUNT(script), 5, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, "There is no slot between"));
    LUDO_CHECK(left_behind.writes == 0);
}

static void check_a_read_only_palette_gets_no_ramp(void) {
    static const char file[] =
        "use \"nekomata\"\npub const SLOTS: [3]nekomata.PaletteSlot = {\n"
        "  { name = \"a\", colour = 0x000000 },\n  { name = \"b\", colour = 0x123456 },\n"
        "  { name = \"c\", colour = 0xffffff },\n}\nconst MINE: f32 = 1.0\n";
    static const file_change folder[] = {{.path = "palette.ludo", .text = file}, THE_LIBRARY};
    static const held script[] = {WAIT(1), CLICK_WITH(shift, 370, 300), WAIT(1)};
    const char *const shows[] = {
        in_frame(2, written("palette.ludo is read-only. Nothing can be", 850, 654, 8, TEXT)),
        in_frame(4, written("slot 1 of 3", 890, 126, 16, TEXT)),
    };
    const play how = tab_play(script, COUNT(script), 4, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, file) == 0);
}

/* ---- Greyscale --------------------------------------------------------------------------- */

/* Rooftops' red, and the grey of its lightness, worked out as the ramp is. */
#define RED_IS(colour) filled(42, 312, 121, 151, colour)
enum { RED_COLOUR = 0xff004d, RED_GREY = 0x8a8a8a };
#define BUTTON_IS(text_colour) written("Greyscale (L)", 626, 364, 16, text_colour)

/* L and the button each turn it on and off. Only the swatches are grey: not their bands, not the
   colour beside them, nor the sprite, and the file is not written. */
static void check_the_swatches_turn_grey(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, {.path = "cat.png", .text = ROOFTOPS_CAT}};
    static const held script[] = {
        ON(CLICK, RED), KEYS(letter_l),       KEYS(letter_l), ON(CLICK, GREYSCALE),
        WAIT(1),        ON(CLICK, GREYSCALE), WAIT(1),        KEYS(letter_l)};
    const char *const shows[] = {
        in_frame(2, RED_IS(RED_COLOUR)),
        in_frame(2, BUTTON_IS(TEXT)),
        in_frame(3, filled(42, 136, 121, 150, 0x000000)),
        in_frame(3, filled(175, 136, 122, 150, 0x2e2e2e)),
        in_frame(3, filled(267, 136, 30, 150, 0x1d2b53)),
        in_frame(3, filled(309, 136, 121, 150, 0x4c4c4c)),
        in_frame(3, filled(442, 136, 122, 150, 0xf4f4f4)),
        in_frame(3, RED_IS(RED_GREY)),
        in_frame(3, filled(133, 312, 30, 151, RED_COLOUR)),
        in_frame(3, filled(175, 489, 122, 151, 0xd8d8d8)),
        in_frame(3, filled(890, 164, 170, 90, RED_COLOUR)),
        in_frame(3, filled(1080, 164, 170, 90, RED_COLOUR)),
        in_frame(3, written("ff004d", 958, 305, 16, TEXT)),
        in_frame(3, filled(594, 354, 272, 36, ACCENT)),
        in_frame(3, BUTTON_IS(BACK)),
        in_frame(5, RED_IS(RED_COLOUR)),
        in_frame(5, filled(594, 354, 272, 36, SURFACE)),
        in_frame(9, RED_IS(RED_GREY)),
        in_frame(12, RED_IS(RED_COLOUR)),
        in_frame(13, RED_IS(RED_GREY)),
    };
    const play how =
        tab_play(script, COUNT(script), 14, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(pixel_at(742, 164) == 0x1d2b53); /* the cat's ear, with the palette */
    LUDO_CHECK(left_behind.writes == 0);
}

/* A change shows as its grey, in the frame that it is made and in the one that undoes it, and what
   is written is the colour. */
static void check_the_greys_follow_the_palette(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {KEYS(letter_l), ON(CLICK, DARK_PURPLE), ON(SHIFT_CLICK, YELLOW),
                                  KEYS(undo)};
    const char *const shows[] = {
        in_frame(3, RED_IS(RED_GREY)),
        in_frame(5, RED_IS(0x969696)),
        in_frame(7, RED_IS(RED_GREY)),
    };
    play how = tab_play(script, COUNT(script) - 2, 6, folder, COUNT(folder), shows, 2);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(strcmp(left_behind.palette, with_ramp()) == 0);
    how = tab_play(script, COUNT(script), 8, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
}

static void check_greyscale_stays_when_the_file_is_read_again(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY, {62, "palette.ludo", with_ramp(), 0, 0}};
    static const held script[] = {KEYS(letter_l)};
    const char *const shows[] = {in_frame(1, RED_IS(RED_GREY)), in_frame(121, RED_IS(0x969696))};
    const play how =
        tab_play(script, COUNT(script), 121, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(plays(&how));
}

/* It changes nothing in the file, so a file that is never written can be seen in grey too. */
static void check_a_read_only_palette_turns_grey(void) {
    static const file_change folder[] = {
        {.path = "palette.ludo",
         .text = "use \"nekomata\"\npub const SLOTS: [1]nekomata.PaletteSlot = {\n"
                 "  { name = \"a\", colour = 0xff004d },\n}\nconst MINE: f32 = 1.0\n"},
        THE_LIBRARY};
    static const held script[] = {KEYS(letter_l)};
    const char *const shows[] = {in_frame(1, filled(42, 136, 121, 504, RED_GREY))};
    const play how = tab_play(script, COUNT(script), 2, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, "palette.ludo is read-only. Nothing"));
}

/* An l into each of the tab's fields is a letter and no more: while the field is open, and in the
   frames whose press opens it and whose Enter closes it. Nor is Ctrl+L this shortcut. */
static void check_an_l_that_is_typed_is_a_letter(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
#define WITH_L .frames = 1, .keys = letter_l, .key_count = COUNT(letter_l)
#define L_AND_PRESS(x, y)                                                                          \
    {WITH_L, .pointer = {AT(x, y), .down = 1u << LUDO_POINTER_LEFT}}, POINT(x, y)
#define TYPE_L {WITH_L, .text = "l"}, WAIT(1)
    static const ludo_key enter_and_l[] = {LUDO_KEY_ENTER, LUDO_KEY_L};
    static const held name[] = {ON(CLICK, RED), ON(L_AND_PRESS, NAME), TYPE_L, KEYS(enter_and_l)};
    static const held hex[] = {ON(CLICK, RED), ON(L_AND_PRESS, HEX), TYPE_L, KEYS(enter)};
    static const held number[] = {ON(CLICK, RED), ON(CLICK, DIAL), ON(L_AND_PRESS, DIAL), TYPE_L,
                                  KEYS(enter)};
    static const held command[] = {KEYS(control_l)};
    const char *const named[] = {in_frame(8, written("l", 890, 150, 8, TEXT))};
    const char *const refused[] = {in_frame(6, outlined(950, 298, 120, 30, 1, ACCENT))};
    const char *const counted[] = {in_frame(8, outlined(890, 465, 88, 30, 1, ACCENT))};
    play how = tab_play(name, COUNT(name), 8, folder, COUNT(folder), named, 1);
    LUDO_CHECK(never_does("tools.ludo", how, RED_IS(RED_GREY)));
    LUDO_CHECK(strstr(left_behind.palette, "\"l\"") != NULL);
    how = tab_play(hex, COUNT(hex), 8, folder, COUNT(folder), refused, 1);
    LUDO_CHECK(never_does("tools.ludo", how, RED_IS(RED_GREY)));
    how = tab_play(number, COUNT(number), 10, folder, COUNT(folder), counted, 1);
    LUDO_CHECK(never_does("tools.ludo", how, RED_IS(RED_GREY)));
    how = tab_play(command, COUNT(command), 2, folder, COUNT(folder), NULL, 0);
    LUDO_CHECK(never_does("tools.ludo", how, RED_IS(RED_GREY)));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_shift_and_a_click_make_a_ramp();
    check_a_ramp_needs_a_slot_between();
    check_a_ramp_needs_another_slot();
    check_a_read_only_palette_gets_no_ramp();
    check_the_swatches_turn_grey();
    check_the_greys_follow_the_palette();
    check_greyscale_stays_when_the_file_is_read_again();
    check_a_read_only_palette_turns_grey();
    check_an_l_that_is_typed_is_a_letter();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
