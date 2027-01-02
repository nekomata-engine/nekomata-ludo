/* The Animation tab as it plays: the band, the rows with their blocks, and the sprites. */
#include "test.h"
#include "tools_play.h"

#define SPRITES PNG("sprites.png", FOUR_SPRITES)

static const ludo_key play_key[] = {LUDO_KEY_P};
static const ludo_key home[] = {LUDO_KEY_HOME};
static const ludo_key up[] = {LUDO_KEY_UP};
static const ludo_key down[] = {LUDO_KEY_DOWN};

/* The middles of the first three previews. */
#define IDLE 263, 158
#define WALK 346, 158
#define BONK 429, 158

#define TIME_IS(words) written(words, 988, 203, 8, DIM)

/* ---- The band ---------------------------------------------------------------------------- */

/* The cat's three animations play side by side. A frame is 16.7 ms: the walk changes its sprite
   after 150, and the bonk does twice and then stays. */
static void check_the_cat_plays(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(2, written("3 animations in animations/cat.ludo", 30, 99, 16, DIM)),
        in_frame(2, written("idle", 235, 189, 8, TEXT)),
        in_frame(2, written("walk", 318, 189, 8, TEXT)),
        in_frame(2, written("bonk", 401, 189, 8, TEXT)),
        in_frame(2, TIME_IS("16 / 1350 ms")),
        in_frame(32, TIME_IS("516 / 1350 ms")),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 2, folder, COUNT(folder), shows, 5));
    LUDO_CHECK(pixel_at(IDLE) == DARK_BLUE && pixel_at(WALK) == DARK_BLUE);
    LUDO_CHECK(pixel_at(BONK) == PEACH);
    LUDO_CHECK(tab_plays(script, COUNT(script), 11, folder, COUNT(folder), shows, 5));
    LUDO_CHECK(pixel_at(IDLE) == DARK_BLUE && pixel_at(WALK) == PEACH);
    LUDO_CHECK(tab_plays(script, COUNT(script), 7, folder, COUNT(folder), shows, 5));
    LUDO_CHECK(pixel_at(WALK) == DARK_BLUE && pixel_at(BONK) == DARK_BLUE);
    LUDO_CHECK(tab_plays(script, COUNT(script), 86, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(IDLE) == DARK_BLUE && pixel_at(BONK) == PEACH);
    LUDO_CHECK(left_behind.writes == 0);
}

/* An event is shown for 0.4 s from when it happened. The walk's comes again after 300 ms, and the
   bonk's only after a restart. */
static void check_events_flash(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, WAIT(28), KEYS(home)};
    const char *const bonk = written("bonk", 401, 201, 8, ACCENT);
    const char *const shows[] = {
        in_frame(2, written("step", 318, 201, 8, ACCENT)),  in_frame(2, bonk),  in_frame(25, bonk),
        in_frame(30, written("step", 318, 201, 8, ACCENT)), in_frame(31, bonk),
    };
    const play how =
        tab_play(script, COUNT(script), 60, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(26, bonk)));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(30, bonk)));
}

/* Of two events in one frame the later one is shown, also where the round ended between them. */
static void check_the_last_event_is_shown(void) {
    static const file_change folder[] = {THE_ANIM_LIBRARY,
                                         {.path = "animations/a.ludo",
                                          .text =
                                              "use \"anim\"\n"
                                              "pub const ANIMATIONS: [1]anim.Animation = {\n"
                                              "  { name = \"a\", first = 0, count = 3 },\n}\n"
                                              "pub const FRAMES: [3]anim.AnimationFrame = {\n"
                                              "  { sprite = 1, ms = 5, event = \"first\" },\n"
                                              "  { sprite = 1, ms = 20, event = \"second\" },\n"
                                              "  { sprite = 1, ms = 5, event = \"third\" },\n}\n"}};
    static const held script[] = {OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(2, written("second", 235, 201, 8, ACCENT)),
        in_frame(3, written("first", 235, 201, 8, ACCENT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 3, folder, COUNT(folder), shows, COUNT(shows)));
}

/* Pause, restart while it stands still, a quarter of the speed, and twice the speed, by keys and
   by the buttons. */
static void check_the_speed_and_the_pause(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {
        OPEN_ANIMATION,   KEYS(play_key) /* in 3 */,
        WAIT(6),          KEYS(home) /* in 11 */,
        CLICK(1030, 180), KEYS(play_key) /* in 15 */,
        WAIT(10),         CLICK(1226, 180) /* let go in 28 */,
        CLICK(1040, 145), CLICK(1180, 145) /* let go in 32 */,
    };
    const char *const shows[] = {
        in_frame(2, written("Pause", 1003, 135, 16, TEXT)),
        in_frame(2, filled(1154, 162, 47, 26, ACCENT)),
        in_frame(3, written("Play", 1011, 135, 16, TEXT)),
        in_frame(10, TIME_IS("16 / 1350 ms")),
        in_frame(11, TIME_IS("0 / 1350 ms")),
        in_frame(14, filled(988, 162, 88, 26, ACCENT)),
        in_frame(14, filled(1154, 162, 47, 26, SURFACE)),
        in_frame(15, written("Pause", 1003, 135, 16, TEXT)),
        in_frame(25, TIME_IS("45 / 1350 ms")),
        in_frame(28, TIME_IS("87 / 1350 ms")),
        in_frame(30, TIME_IS("120 / 1350 ms")),
        in_frame(31, TIME_IS("120 / 1350 ms")),
        in_frame(32, TIME_IS("0 / 1350 ms")),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 33, folder, COUNT(folder), shows, COUNT(shows)));
}

/* ---- The rows ---------------------------------------------------------------------------- */

/* A ms is half a pixel. The block that is shown has a blue edge, and the line goes through it. */
static void check_the_blocks_are_on_the_ruler(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION};
    const char *const shows[] = {
        written("200", 528, 224, 8, MUTED),
        filled(525, 234, 1, 6, MUTED),
        written("walk", 243, 288, 16, DIM),
        written("loop", 247, 311, 8, TEXT),
        written("once", 247, 355, 8, TEXT),
        filled(425, 252, 599, 28, SURFACE),
        outlined(425, 252, 599, 28, 1, ACCENT),
        written("1 1200ms", 453, 262, 8, TEXT),
        outlined(1025, 252, 74, 28, 1, BORDER),
        written("2 150", 1053, 262, 8, TEXT),
        written("step", 434, 286, 8, ACCENT),
        written("bonk", 434, 330, 8, ACCENT),
        in_frame(2, filled(432, 240, 2, 42, DANGER)),
        in_frame(20, outlined(500, 296, 74, 28, 1, BORDER)),
        in_frame(12, outlined(500, 296, 74, 28, 1, ACCENT)),
        in_frame(12, filled(516, 284, 2, 42, DANGER)),
        in_frame(60, filled(704, 328, 2, 42, DANGER)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 61, folder, COUNT(folder), shows, COUNT(shows)));
    /* The sprite in the walk's second block. */
    LUDO_CHECK(pixel_at(514, 310) == PEACH);
}

/* Seven, of which one has no frames and one is longer than the ruler. */
#define SEVEN                                                                                      \
    "use \"anim\"\n"                                                                               \
    "pub const ANIMATIONS: [7]anim.Animation = {\n"                                                \
    "  { name = \"a\", first = 0, count = 1 },\n  { name = \"b\", first = 1, count = 2 },\n"       \
    "  { name = \"c\", first = 3, count = 0 },\n  { name = \"d\", first = 3, count = 1 },\n"       \
    "  { name = \"e\", first = 4, count = 1 },\n  { name = \"f\", first = 5, count = 1 },\n"       \
    "  { name = \"g\", first = 6, count = 1 },\n}\n"                                               \
    "pub const FRAMES: [7]anim.AnimationFrame = {\n"                                               \
    "  { sprite = 1, ms = 1640 },\n  { sprite = 1, ms = 1600 },\n"                                 \
    "  { sprite = 1, ms = 3000, event = \"a_long_way_to_go\" },\n  { sprite = 1, ms = 1 },\n"      \
    "  { sprite = 99, ms = 100 },\n  { sprite = 1, ms = 100 },\n  { sprite = 1, ms = 100 },\n}\n"

static void check_nothing_is_drawn_beside_the_rows(void) {
    static const file_change folder[] = {
        THE_ANIM_LIBRARY, SPRITES, {.path = "animations/long.ludo", .text = SEVEN}};
    static const held script[] = {OPEN_ANIMATION, WAIT(120)};
    const char *const shows[] = {
        filled(425, 252, 819, 28, SURFACE),
        /* The second begins at 1225, and 25 pixels are left: none for a picture or a number. */
        filled(1225, 296, 25, 28, SURFACE),
        written("a_", 1234, 286, 8, ACCENT),
        /* However short, it can be seen. */
        filled(425, 384, 23, 28, SURFACE),
    };
    const play how =
        tab_play(script, COUNT(script), 120, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, "text='1600'"));
    LUDO_CHECK(never_does("tools.ludo", how, "text='1 3000"));
}

/* Five rows are shown. Up and Down go no further than the list, and bring the selected one into
   view. A press selects too, and the time beside the speed is of that one. */
static void check_a_row_is_selected(void) {
    static const file_change folder[] = {
        THE_ANIM_LIBRARY, SPRITES, {.path = "animations/many.ludo", .text = SEVEN}};
    static const held script[] = {OPEN_ANIMATION,
                                  KEYS(up),
                                  KEYS(down),
                                  KEYS(down) /* in 7 */,
                                  KEYS(down),
                                  KEYS(down),
                                  KEYS(down) /* in 13 */,
                                  KEYS(down),
                                  KEYS(down) /* in 17 */,
                                  KEYS(up),
                                  KEYS(up),
                                  KEYS(up),
                                  KEYS(up),
                                  KEYS(up) /* in 27 */,
                                  CLICK(700, 420) /* in 29 */};
    const char *const shows[] = {
        in_frame(3, written("a", 243, 244, 16, TEXT)),
        in_frame(3, outlined(235, 130, 56, 56, 1, ACCENT)),
        in_frame(7, written("c", 243, 332, 16, TEXT)),
        in_frame(7, filled(235, 328, 3, 42, ACCENT)),
        in_frame(7, TIME_IS("no animation frames")),
        in_frame(7, outlined(401, 130, 56, 56, 1, ACCENT)),
        in_frame(13, written("b", 243, 244, 16, DIM)),
        in_frame(13, written("f", 243, 420, 16, TEXT)),
        in_frame(17, written("d", 243, 244, 16, DIM)),
        in_frame(17, written("g", 243, 376, 16, TEXT)),
        in_frame(17, written("+ Add", 290, 429, 16, TEXT)),
        in_frame(27, written("b", 243, 244, 16, TEXT)),
        in_frame(29, written("f", 243, 420, 16, TEXT)),
        in_frame(29, outlined(650, 130, 56, 56, 1, ACCENT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 30, folder, COUNT(folder), shows, COUNT(shows)));
    /* The sheet has no sprite 99, and nothing is drawn for it, as for the one with no frames. */
    LUDO_CHECK(pixel_at(595, 158) == BACK && pixel_at(429, 158) == BACK);
    LUDO_CHECK(pixel_at(263, 158) == DARK_BLUE);
}

/* ---- The sprites ------------------------------------------------------------------------- */

/* Dark blue is changed in the Palette tab, and the file cannot be written. Undo is there when the
   author comes back. */
static void check_the_sprites_have_the_open_palette(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY,
                                  CAT,      THE_ANIM_LIBRARY,
                                  SPRITES,  {.failing_writes = LUDO_FILE_FAILED}};
    static const held script[] = {SET_DARK_BLUE("f0a050"), OPEN_ANIMATION, WAIT(5),
                                  CLICK(60, 40),           KEYS(undo),     OPEN_ANIMATION};
    LUDO_CHECK(tab_plays(script, COUNT(script), 12, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(pixel_at(IDLE) == ORANGE);
    const char *const shows[] = {
        in_frame(17, written("not saved", 890, 99, 16, DANGER)),
        in_frame(17, DARK_BLUE_IS(ORANGE)),
        in_frame(18, DARK_BLUE_IS(DARK_BLUE)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 21, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(IDLE) == DARK_BLUE);
}

/* Two sizes smaller in the Palette tab: of 8 by 8, cell 2 is the other half of dark blue. */
static void check_the_cell_is_the_one_of_the_palette_tab(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {CLICK(610, 450), CLICK(610, 450), OPEN_ANIMATION};
    LUDO_CHECK(tab_plays(script, COUNT(script), 6, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(pixel_at(BONK) == DARK_BLUE);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_cat_plays();
    check_events_flash();
    check_the_last_event_is_shown();
    check_the_speed_and_the_pause();
    check_the_blocks_are_on_the_ruler();
    check_nothing_is_drawn_beside_the_rows();
    check_a_row_is_selected();
    check_the_sprites_have_the_open_palette();
    check_the_cell_is_the_one_of_the_palette_tab();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
