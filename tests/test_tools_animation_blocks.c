/* The blocks of the Animation tab are worked on with the mouse: their times, their order and their
   animation events. Also the time axis that they are on. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

#define SPRITES PNG("sprites.png", FOUR_SPRITES)

static const ludo_key shift[] = {LUDO_KEY_LEFT_SHIFT};
static const ludo_key delete_key[] = {LUDO_KEY_DELETE};
static const ludo_key escape[] = {LUDO_KEY_ESCAPE};
static const ludo_key backspace[] = {LUDO_KEY_BACKSPACE};

/* PRESS with keys held. */
#define PRESS_WITH(list, x, y)                                                                     \
    {                                                                                              \
        .frames = 1, .keys = (list), .key_count = COUNT(list), .pointer = {                        \
            AT(x, y),                                                                              \
            .down = 1u << LUDO_POINTER_LEFT                                                        \
        }                                                                                          \
    }
/* From one place to another in three frames. */
#define DRAG_TO(x, y, to_x, to_y) PRESS(x, y), PRESS(to_x, to_y), POINT(to_x, to_y)

/* A ms is half a pixel, from 425 on. The walk has 150 and 150 ms, and the bonk 80, 80 and 400. */
#define WALK_Y 310
#define BONK_Y 354
#define WALK_BLOCK(x, w, colour) filled(x, 296, w, 28, colour)

#define WALK_TAKEN(words, x) written(words, (x) + 28, 306, 8, BACK)
#define BONK_BLOCK(x, w, colour) filled(x, 340, w, 28, colour)

#define WALK_FRAMES "  { sprite = 1, ms = 150, event = \"step\" },\n  { sprite = 2, ms = 150 },\n"
#define BONK_FRAMES                                                                                \
    "  { sprite = 2, ms = 80, event = \"bonk\" },\n  { sprite = 1, ms = 80 },\n"                   \
    "  { sprite = 2, ms = 400 },\n"

/* Plays over the cat, and the file is this at the end, after so many writes. */
static bool leaves(const held *script, size_t script_count, unsigned frames,
                   const char *const *shows, size_t show_count, const char *file, size_t writes) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    if (!tab_plays(script, script_count, frames, folder, COUNT(folder), shows, show_count)) {
        return false;
    }
    if (strcmp(left_behind.animation, file) != 0 || left_behind.writes != writes) {
        (void)fprintf(stderr, "after %u writes the file is\n%s", (unsigned)left_behind.writes,
                      left_behind.animation);
        return false;
    }
    return true;
}

#define CAT_PLAYS(script, frames, shows, file, writes)                                             \
    LUDO_CHECK(leaves(script, COUNT(script), frames, shows, COUNT(shows), file, writes))

/* ---- Times ------------------------------------------------------------------------------------
 */

/* 13 pixels are 26 ms. A grip is taken from both of its sides, and the whole drag is one step. */
static void check_an_edge_changes_the_time(void) {
    static const held script[] = {OPEN_ANIMATION, PRESS(501, WALK_Y) /* 3 */, PRESS(508, WALK_Y),
                                  PRESS(514, WALK_Y), POINT(514, WALK_Y) /* 6 */};
    static const held undone[] = {OPEN_ANIMATION, DRAG_TO(497, WALK_Y, 510, WALK_Y), KEYS(undo)};
    const char *const shows[] = {
        in_frame(3, WALK_BLOCK(425, 74, SELECTION)), in_frame(4, WALK_BLOCK(425, 79, SELECTION)),
        in_frame(4, WALK_TAKEN("1 160", 425)),       in_frame(5, WALK_TAKEN("1 180ms", 425)),
        in_frame(6, WALK_BLOCK(515, 74, SURFACE)),
    };
    CAT_PLAYS(script, 7, shows, cat_with("1, ms = 150, event", "1, ms = 180, event"), 1);
    const char *const again[] = {in_frame(5, WALK_TAKEN("1 180ms", 425)),
                                 in_frame(6, WALK_TAKEN("1 150", 425))};
    CAT_PLAYS(undone, 8, again, cat(), 2);
}

static void check_shift_makes_it_finer(void) {
    static const held script[] = {
        OPEN_ANIMATION,
        PRESS(500, WALK_Y),
        PRESS_WITH(shift, 513, WALK_Y),
        PRESS(513, WALK_Y),
        PRESS_WITH(shift, 512, WALK_Y),
        {.frames = 1, .keys = shift, .key_count = COUNT(shift), .pointer = {AT(513, WALK_Y)}}};
    const char *const shows[] = {in_frame(4, WALK_TAKEN("1 176ms", 425)),
                                 in_frame(5, WALK_TAKEN("1 180ms", 425)),
                                 in_frame(6, WALK_TAKEN("1 174ms", 425))};
    CAT_PLAYS(script, 9, shows, cat_with("1, ms = 150, event", "1, ms = 176, event"), 1);
}

/* It can be seen still, and is pressed by what is seen. From there the way of the pointer counts.
 */
static void check_a_block_lasts_a_ms_at_least(void) {
    static const held script[] = {OPEN_ANIMATION, DRAG_TO(500, WALK_Y, 100, WALK_Y)};
    static const held back[] = {OPEN_ANIMATION, DRAG_TO(500, WALK_Y, 100, WALK_Y),
                                DRAG_TO(449, WALK_Y, 454, WALK_Y)};
    const char *const shows[] = {in_frame(4, WALK_BLOCK(425, 23, SELECTION)),
                                 in_frame(4, WALK_BLOCK(449, 74, SURFACE))};
    CAT_PLAYS(script, 7, shows, cat_with("1, ms = 150, event", "1, ms = 1, event"), 1);
    CAT_PLAYS(back, 9, shows, cat_with("1, ms = 150, event", "1, ms = 10, event"), 2);
}

/* The keys that change something wait until it ends. */
static void check_the_keys_wait_for_a_drag(void) {
    static const ludo_key all[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z, LUDO_KEY_DELETE,
                                   LUDO_KEY_DOWN};
    static const held script[] = {OPEN_ANIMATION, PRESS(500, WALK_Y), PRESS_WITH(all, 510, WALK_Y),
                                  POINT(510, WALK_Y)};
    const char *const shows[] = {in_frame(5, WALK_TAKEN("1 170", 425))};
    CAT_PLAYS(script, 7, shows, cat_with("1, ms = 150, event", "1, ms = 170, event"), 1);
}

/* ---- Places ------------------------------------------------------------------------------------
 */

/* The first of the bonk goes to the last one's place, by a drop on that and by one after it. */
static void check_a_block_is_moved(void) {
    static const held onto[] = {OPEN_ANIMATION, DRAG_TO(440, BONK_Y, 600, BONK_Y)};
    static const held after[] = {OPEN_ANIMATION, DRAG_TO(440, BONK_Y, 1100, 600)};
    static const held to_first[] = {OPEN_ANIMATION, DRAG_TO(600, BONK_Y, 430, BONK_Y)};
    static const held undone[] = {OPEN_ANIMATION, DRAG_TO(440, BONK_Y, 600, BONK_Y), KEYS(undo)};
    const char *const moved = "  { sprite = 1, ms = 80 },\n  { sprite = 2, ms = 400 },\n"
                              "  { sprite = 2, ms = 80, event = \"bonk\" },\n";
    const char *const shows[] = {
        in_frame(4, BONK_BLOCK(425, 39, SELECTION)),
        in_frame(5, BONK_BLOCK(665, 39, SELECTION)),
        in_frame(5, written("bonk", 674, 330, 8, ACCENT)),
    };
    CAT_PLAYS(onto, 7, shows, cat_with(BONK_FRAMES, moved), 1);
    CAT_PLAYS(after, 7, shows, cat_with(BONK_FRAMES, moved), 1);
    const char *const first[] = {in_frame(5, BONK_BLOCK(425, 199, SELECTION))};
    CAT_PLAYS(to_first, 7, first,
              cat_with(BONK_FRAMES, "  { sprite = 2, ms = 400 },\n"
                                    "  { sprite = 2, ms = 80, event = \"bonk\" },\n"
                                    "  { sprite = 1, ms = 80 },\n"),
              1);
    const char *const again[] = {in_frame(6, BONK_BLOCK(425, 39, SELECTION))};
    CAT_PLAYS(undone, 8, again, cat(), 2);
}

/* On itself, before the first, and where it is only pressed. */
static void check_a_block_that_stays(void) {
    static const held script[] = {OPEN_ANIMATION, DRAG_TO(440, BONK_Y, 455, BONK_Y), WAIT(24),
                                  DRAG_TO(440, BONK_Y, 300, BONK_Y), CLICK(600, BONK_Y)};
    const char *const shows[] = {in_frame(5, BONK_BLOCK(425, 39, SELECTION)),
                                 in_frame(5, written("Undo", 750, 135, 16, MUTED)),
                                 in_frame(34, BONK_BLOCK(505, 199, SELECTION))};
    CAT_PLAYS(script, 36, shows, "", 0);
}

/* The next one is selected then, and the last where there is none. */
static void check_a_block_is_deleted(void) {
    static const held script[] = {OPEN_ANIMATION, CLICK(480, BONK_Y), KEYS(delete_key) /* 5 */};
    static const held all[] = {OPEN_ANIMATION,           CLICK(480, BONK_Y),
                               KEYS(delete_key),         KEYS(backspace) /* 7 */,
                               KEYS(delete_key) /* 9 */, KEYS(delete_key) /* none is left */};
    static const held undone[] = {OPEN_ANIMATION, CLICK(480, BONK_Y), KEYS(delete_key), KEYS(undo)};
    static const held none[] = {OPEN_ANIMATION, CLICK(300, BONK_Y), KEYS(delete_key)};
    const char *const shows[] = {in_frame(5, BONK_BLOCK(465, 199, SELECTION))};
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    LUDO_CHECK(tab_plays(script, COUNT(script), 7, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.animation, "  { sprite = 2, ms = 80, event = \"bonk\" },\n"
                                             "  { sprite = 2, ms = 400 },\n}") != NULL);
    const char *const fewer[] = {in_frame(7, BONK_BLOCK(425, 39, SELECTION)),
                                 in_frame(9, written("no animation frames", 988, 203, 8, DIM))};
    LUDO_CHECK(tab_plays(all, COUNT(all), 12, folder, COUNT(folder), fewer, COUNT(fewer)));
    LUDO_CHECK(left_behind.writes == 3);
    LUDO_CHECK(strstr(left_behind.animation, "first = 4, count = 0 },") != NULL);
    /* Its event went with it. */
    LUDO_CHECK(strstr(left_behind.animation, "BONK_EVENT") == NULL);
    const char *const again[] = {in_frame(7, BONK_BLOCK(465, 39, SELECTION))};
    CAT_PLAYS(undone, 9, again, cat(), 2);
    LUDO_CHECK(leaves(none, COUNT(none), 7, NULL, 0, "", 0));
}

/* ---- Animation events ---------------------------------------------------------------------------
 */

#define TWICE(x, y) CLICK(x, y), CLICK(x, y)
#define EVENT_FIELD(x) outlined(x, 286, 200, 38, 1, ACCENT)
#define BESIDE_FIRST(words) written(words, 633, 301, 8, DANGER)
#define BESIDE(words, colour) written(words, 708, 301, 8, colour)

/* The constant follows. An event that two frames have has one. */
static void check_an_event_is_named(void) {
    static const held script[] = {OPEN_ANIMATION, TWICE(540, WALK_Y) /* pressed in 5 */, WAIT(1),
                                  TYPE("land") /* 8 */, KEYS(enter) /* 9 */};
    static const held undone[] = {OPEN_ANIMATION, TWICE(540, WALK_Y), WAIT(1),
                                  TYPE("step"),   KEYS(enter),        KEYS(undo) /* 11 */};
    static const held again[] = {OPEN_ANIMATION, TWICE(430, 287) /* on the flag */, WAIT(1),
                                 TYPE("stamp"), KEYS(enter)};
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    const char *const shows[] = {
        in_frame(5, EVENT_FIELD(500)),
        in_frame(5, written("name", 512, 297, 16, MUTED)),
        in_frame(5, BESIDE("Enter: no animation event  Esc: cancel", DIM)),
        in_frame(8, BESIDE("Enter: name  Esc: cancel", DIM)),
        in_frame(9, written("land", 509, 286, 8, ACCENT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 11, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.animation, "pub const STEP_EVENT: string = \"step\"\n"
                                             "pub const LAND_EVENT: string = \"land\"\n") != NULL);
    LUDO_CHECK(strstr(left_behind.animation, "2, ms = 150, event = \"land\" },") != NULL);
    const char *const both[] = {in_frame(9, written("step", 509, 286, 8, ACCENT))};
    CAT_PLAYS(undone, 13, both, cat(), 2);
    const char *const held_name[] = {in_frame(5, EVENT_FIELD(425)),
                                     in_frame(5, written("step", 433, 297, 16, BACK))};
    LUDO_CHECK(tab_plays(again, COUNT(again), 11, folder, COUNT(folder), held_name, 2));
    LUDO_CHECK(strstr(left_behind.animation, "STAMP_EVENT: string = \"stamp\"") != NULL);
    LUDO_CHECK(strstr(left_behind.animation, "STEP_EVENT") == NULL);
}

static void check_an_event_is_taken_away(void) {
    static const held script[] = {OPEN_ANIMATION, TWICE(440, WALK_Y), WAIT(1), KEYS(backspace),
                                  KEYS(enter)};
    static const held left_be[] = {OPEN_ANIMATION, TWICE(440, WALK_Y), WAIT(1), KEYS(backspace),
                                   KEYS(escape)};
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    const char *const shows[] = {in_frame(9, written("name", 437, 297, 16, MUTED))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 12, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1 && strstr(left_behind.animation, "step") == NULL);
    LUDO_CHECK(strstr(left_behind.animation, "STEP_EVENT") == NULL);
    CAT_PLAYS(left_be, 12, shows, "", 0);
}

/* Enter does nothing where there is a reason. */
static void check_an_event_is_refused_as_it_is_typed(void) {
    static const file_change folder[] = {
        THE_ANIM_LIBRARY,
        {.path = "animations/a.ludo",
         .text = "use \"anim\"\npub const ANIMATIONS: [2]anim.Animation = {\n"
                 "  { name = \"a\", first = 0, count = 1 },\n"
                 "  { name = \"hit_event\", first = 1, count = 2 },\n}\n"
                 "pub const FRAMES: [3]anim.AnimationFrame = {\n  { sprite = 1, ms = 100 },\n"
                 "  { sprite = 1, ms = 1500 },\n  { sprite = 1, ms = 100 },\n}\n"}};
    static const held script[] = {
        OPEN_ANIMATION, TWICE(440, WALK_Y), WAIT(1),         TYPE("H") /* 8 */,
        TYPE("7"),      TYPE("_") /* 10 */, KEYS(backspace), TYPE("hit") /* 13 */,
        KEYS(enter),    TYPE("s") /* 16 */};
    const char *const shows[] = {
        in_frame(8, BESIDE_FIRST("a name has only small letters, digits and _")),
        in_frame(9, BESIDE_FIRST("a name begins with a letter or _")),
        in_frame(10, BESIDE_FIRST("_ alone is no name")),
        in_frame(13, BESIDE_FIRST("an animation has the constant of this animation event")),
        in_frame(15, EVENT_FIELD(425)),
        in_frame(16, written("Enter: name  Esc: cancel", 633, 301, 8, DIM)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 17, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
    /* At the right of the rows the field is moved in, and the words are at its left. */
    static const held right[] = {OPEN_ANIMATION, TWICE(1200, WALK_Y), WAIT(1), TYPE("H")};
    const char *const moved[] = {
        in_frame(8, EVENT_FIELD(1050)),
        in_frame(8, written("a name has only small letters, digits and _", 698, 301, 8, DANGER)),
    };
    LUDO_CHECK(tab_plays(right, COUNT(right), 9, folder, COUNT(folder), moved, COUNT(moved)));
}

/* The second press has to be soon, on the same block, and not on its edge. */
static void check_what_is_no_double_click(void) {
    static const held soon[] = {OPEN_ANIMATION, CLICK(540, WALK_Y) /* 3 */, WAIT(21),
                                CLICK(540, WALK_Y) /* 26 */};
    static const held late[] = {OPEN_ANIMATION, CLICK(540, WALK_Y), WAIT(22), CLICK(540, WALK_Y)};
    static const held other[] = {OPEN_ANIMATION, CLICK(540, WALK_Y), CLICK(440, WALK_Y),
                                 CLICK(540, WALK_Y)};
    static const held edge[] = {OPEN_ANIMATION, TWICE(574, WALK_Y)};
    static const held dropped[] = {OPEN_ANIMATION, DRAG_TO(540, WALK_Y, 440, WALK_Y),
                                   CLICK(540, WALK_Y)};
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    const char *const shows[] = {in_frame(26, EVENT_FIELD(500))};
    LUDO_CHECK(tab_plays(soon, COUNT(soon), 28, folder, COUNT(folder), shows, COUNT(shows)));
    const struct {
        const held *script;
        size_t count;
    } none[] = {
        {late, COUNT(late)}, {other, COUNT(other)}, {edge, COUNT(edge)}, {dropped, COUNT(dropped)}};
    for (size_t i = 0; i < COUNT(none); i++) {
        const play how =
            tab_play(none[i].script, none[i].count, 30, folder, COUNT(folder), NULL, 0);
        LUDO_CHECK(never_does("tools.ludo", how, EVENT_FIELD(500)));
    }
}

/* ---- The time axis -----------------------------------------------------------------------------
 */

/* Two notches make a ms 0.78 pixels wide, and the left stays. */
static void check_the_wheel_zooms(void) {
    static const held script[] = {OPEN_ANIMATION, WHEEL(425, WALK_Y, 2) /* 3 */,
                                  WHEEL(425, 230, -2) /* over the ruler */,
                                  WHEEL(425, 445, -40) /* below the rows */};
    const char *const shows[] = {
        in_frame(3, WALK_BLOCK(425, 116, SURFACE)),
        in_frame(3, WALK_BLOCK(542, 116, SURFACE)),
        in_frame(3, written("100", 506, 224, 8, MUTED)),
        in_frame(4, WALK_BLOCK(425, 74, SURFACE)),
        /* As far as it goes: 1200 ms are 60 pixels, and no block is narrower than 24. */
        in_frame(5, filled(425, 252, 59, 28, SURFACE)),
        in_frame(5, WALK_BLOCK(425, 23, SURFACE)),
        in_frame(5, written("2000", 528, 224, 8, MUTED)),
    };
    CAT_PLAYS(script, 6, shows, "", 0);
}

/* 60 pixels for each notch. What goes off at the left is cut there, and what ludo cannot cut is
   left out. */
static void check_shift_and_the_wheel_scroll(void) {
    static const held script[] = {OPEN_ANIMATION, WHEEL_WITH(shift, 700, WALK_Y, -1) /* 3 */};
    static const held back[] = {OPEN_ANIMATION, WHEEL_WITH(shift, 700, WALK_Y, -1),
                                WHEEL_WITH(shift, 700, WALK_Y, 3) /* 4 */};
    const char *const shows[] = {
        in_frame(3, WALK_BLOCK(425, 14, SURFACE)),
        in_frame(3, WALK_BLOCK(440, 74, SURFACE)),
        in_frame(3, written("200", 468, 224, 8, MUTED)),
        in_frame(3, filled(425, 252, 539, 28, SURFACE)),
    };
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    const play how = tab_play(script, COUNT(script), 3, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, written("step", 374, 286, 8, ACCENT)));
    LUDO_CHECK(tab_plays(script, COUNT(script), 3, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(388, WALK_Y) == BACK && pixel_at(420, WALK_Y) == BACK);
    LUDO_CHECK(pixel_at(454, WALK_Y) == PEACH);
    const char *const again[] = {in_frame(4, WALK_BLOCK(425, 74, SURFACE))};
    CAT_PLAYS(back, 5, again, "", 0);
}

/* A drag goes by the pointer where the axis is zoomed and scrolled: 20 pixels are 26 ms. */
static void check_a_drag_on_another_axis(void) {
    static const held script[] = {OPEN_ANIMATION, WHEEL(425, WALK_Y, 2),
                                  WHEEL_WITH(shift, 700, WALK_Y, -1),
                                  DRAG_TO(482, WALK_Y, 502, WALK_Y)};
    const char *const shows[] = {in_frame(6, WALK_BLOCK(425, 80, SELECTION))};
    CAT_PLAYS(script, 8, shows, cat_with("1, ms = 150, event", "1, ms = 180, event"), 1);
}

/* While a name is typed, the wheel leaves the field where it is. */
static void check_the_wheel_waits_for_a_field(void) {
    static const held script[] = {OPEN_ANIMATION, TWICE(540, WALK_Y), WAIT(1),
                                  WHEEL(900, WALK_Y, 2) /* 8 */};
    const char *const shows[] = {in_frame(8, EVENT_FIELD(500))};
    CAT_PLAYS(script, 9, shows, "", 0);
}

/* ---- How it looks ------------------------------------------------------------------------------
 */

/* ludo has no other cursor to show that an edge can be dragged, so its grip is lit. */
static void check_the_grip(void) {
    static const held script[] = {OPEN_ANIMATION, POINT(501, WALK_Y) /* 3 */, POINT(480, WALK_Y),
                                  PRESS(500, WALK_Y) /* 5 */, PRESS(600, 600)};
    const char *const shows[] = {
        in_frame(2, filled(496, 296, 3, 28, BORDER)), in_frame(3, filled(496, 296, 3, 28, ACCENT)),
        in_frame(4, filled(496, 296, 3, 28, BORDER)), in_frame(5, filled(496, 296, 3, 28, ACCENT)),
        in_frame(6, filled(596, 296, 3, 28, ACCENT)),
    };
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    LUDO_CHECK(tab_plays(script, COUNT(script), 7, folder, COUNT(folder), shows, COUNT(shows)));
}

/* The name of an event ends where the next flag is. */
static void check_the_flags_do_not_overlap(void) {
    static const file_change folder[] = {
        THE_ANIM_LIBRARY,
        {.path = "animations/a.ludo",
         .text = "use \"anim\"\npub const ANIMATIONS: [1]anim.Animation = {\n"
                 "  { name = \"a\", first = 0, count = 3 },\n}\n"
                 "pub const FRAMES: [3]anim.AnimationFrame = {\n"
                 "  { sprite = 1, ms = 70, event = \"landing\" },\n  { sprite = 1, ms = 70 },\n"
                 "  { sprite = 1, ms = 70, event = \"jump_off\" },\n}\n"}};
    static const held script[] = {OPEN_ANIMATION};
    /* 70 pixels, of which the flag has 9. */
    const char *const shows[] = {written("landing", 434, 242, 8, ACCENT),
                                 written("jump_off", 504, 242, 8, ACCENT)};
    LUDO_CHECK(tab_plays(script, COUNT(script), 3, folder, COUNT(folder), shows, COUNT(shows)));
    static const held zoomed[] = {OPEN_ANIMATION, WHEEL(425, WALK_Y, -40)};
    const char *const cut[] = {in_frame(3, written("land", 434, 242, 8, ACCENT))};
    LUDO_CHECK(tab_plays(zoomed, COUNT(zoomed), 3, folder, COUNT(folder), cut, COUNT(cut)));
}

/* ---- Files that change meanwhile ---------------------------------------------------------------
 */

/* The folder is looked at once in 60 frames. The drag is over, and goes on with nothing. */
static void check_an_edit_from_outside_ends_a_drag(void) {
    const file_change folder[] = {
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 30, .path = "animations/cat.ludo", .text = cat_with("ms = 1200", "ms = 1300")}};
    static const held time[] = {
        OPEN_ANIMATION,
        WAIT(50),
        PRESS(500, WALK_Y) /* 53 */,
        {.frames = 20, .pointer = {AT(540, WALK_Y), .down = 1u << LUDO_POINTER_LEFT}},
        POINT(540, WALK_Y)};
    static const held place[] = {
        OPEN_ANIMATION,
        WAIT(50),
        PRESS(440, WALK_Y),
        {.frames = 20, .pointer = {AT(540, WALK_Y), .down = 1u << LUDO_POINTER_LEFT}},
        POINT(540, WALK_Y)};
    const char *const shows[] = {
        in_frame(60, WALK_TAKEN("1 230ms", 425)),
        in_frame(61, SAID("animations/cat.ludo was changed by another")),
        in_frame(61, SAID_BELOW("program and was read again. Your unfinished")),
        in_frame(61, WALK_TAKEN("1 150", 425)),
        in_frame(61, written("1 1300ms", 453, 262, 8, TEXT)),
        in_frame(75, WALK_TAKEN("1 150", 425)),
    };
    LUDO_CHECK(tab_plays(time, COUNT(time), 76, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
    LUDO_CHECK(
        tab_plays(place, COUNT(place), 76, folder, COUNT(folder), shows + 1, COUNT(shows) - 1));
    LUDO_CHECK(left_behind.writes == 0);
}

/* A press selects still. What would change something says why it does not. */
static void check_the_blocks_of_a_file_that_cannot_be_read(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.frame = 30, .failing = LUDO_FILE_FAILED}};
    static const held still[] = {OPEN_ANIMATION, WAIT(60), CLICK(440, WALK_Y)};
    static const held scripts[][7] = {
        {OPEN_ANIMATION, WAIT(60), DRAG_TO(500, WALK_Y, 540, WALK_Y), WAIT(1)},
        {OPEN_ANIMATION, WAIT(60), DRAG_TO(440, WALK_Y, 540, WALK_Y), WAIT(1)},
        {OPEN_ANIMATION, WAIT(60), CLICK(440, WALK_Y), KEYS(delete_key)}};
    const char *const shows[] = {
        in_frame(65, WALK_BLOCK(425, 74, SELECTION)), in_frame(65, WALK_BLOCK(500, 74, SURFACE)),
        in_frame(65, SAID("animations/cat.ludo is read-only. Nothing can be"))};
    const play how = tab_play(still, COUNT(still), 66, folder, COUNT(folder), shows, 2);
    LUDO_CHECK(
        never_does("tools.ludo", how, SAID("animations/cat.ludo is read-only. Nothing can be")));
    for (size_t i = 0; i < COUNT(scripts); i++) {
        LUDO_CHECK(tab_plays(scripts[i], COUNT(scripts[i]), 67, folder, COUNT(folder), shows,
                             COUNT(shows)));
        LUDO_CHECK(left_behind.writes == 0);
    }
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_an_edge_changes_the_time();
    check_shift_makes_it_finer();
    check_a_block_lasts_a_ms_at_least();
    check_the_keys_wait_for_a_drag();
    check_a_block_is_moved();
    check_a_block_that_stays();
    check_a_block_is_deleted();
    check_an_event_is_named();
    check_an_event_is_taken_away();
    check_an_event_is_refused_as_it_is_typed();
    check_what_is_no_double_click();
    check_the_wheel_zooms();
    check_shift_and_the_wheel_scroll();
    check_a_drag_on_another_axis();
    check_the_wheel_waits_for_a_field();
    check_the_grip();
    check_the_flags_do_not_overlap();
    check_an_edit_from_outside_ends_a_drag();
    check_the_blocks_of_a_file_that_cannot_be_read();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
