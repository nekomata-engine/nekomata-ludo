/* Colour ramps, which Shift and a click on a swatch make, and the palette in grey. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

enum { TEXT = 0xd4d4d4, SELECTION = 0xe0c060 };

static const ludo_key shift[] = {LUDO_KEY_LEFT_SHIFT};
static const ludo_key right_shift[] = {LUDO_KEY_RIGHT_SHIFT};
static const ludo_key undo[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};

/* Places on the swatches of Rooftops, four to a row. Three slots are between the first two here. */
#define DARK_PURPLE 370, 200
#define YELLOW 370, 390
#define INDIGO 500, 390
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

/* From `script`, whose last click is with Shift at its frames 3 and 4. The slot that was selected stays
   so, and Ctrl+Z takes the whole ramp back. */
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

/* On the neighbour it says so, and nothing is selected, changed or moved, also when the mouse goes on
   to another swatch before it lets go. */
static void check_a_ramp_needs_a_slot_between(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {ON(CLICK, YELLOW),
                                  {.frames = 1,
                                   .keys = shift,
                                   .key_count = COUNT(shift),
                                   .pointer = {AT(500, 390), .down = 1u << LUDO_POINTER_LEFT}},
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

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_shift_and_a_click_make_a_ramp();
    check_a_ramp_needs_a_slot_between();
    check_a_ramp_needs_another_slot();
    check_a_read_only_palette_gets_no_ramp();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
