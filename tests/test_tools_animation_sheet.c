/* The sprite sheet in the Animation tab: how it is shown, and how its cells become animation
   frames. ludo checks each file that is written here (tools_play.h). */
#include "test.h"
#include "tools_play.h"

#include <string.h>

/* It is 64 by 16. At the first zoom, 4, it is in the middle of its panel: from 337, 537 on, with
   cells of 64 by 64. */
#define SPRITES PNG("sprites.png", FOUR_SPRITES)
/* The middle of each of its cells, and places on the canvas. */
#define CELL(i) 369 + 64 * ((i) - 1), 569
/* A place in the sheet's panel, from the panel's corner. */
#define AT_SHEET(x, y) 235 + (x), 470 + (y)

enum { GREY = 0x828282, BLACK = 0, WHITE = 0xffffff, CYAN = 0x00b4c8 };

static const ludo_key down[] = {LUDO_KEY_DOWN};

/* ---- How it is shown ------------------------------------------------------------------------ */

static void check_the_sheet_is_shown(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION};
    LUDO_CHECK(tab_plays(script, COUNT(script), 2, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(pixel_at(CELL(1)) == DARK_BLUE && pixel_at(CELL(2)) == PEACH);
    LUDO_CHECK(pixel_at(CELL(3)) == RED && pixel_at(CELL(4)) == PINK);
    LUDO_CHECK(pixel_at(333, 569) == GREY && pixel_at(597, 569) == GREY);
    LUDO_CHECK(pixel_at(369, 530) == GREY && pixel_at(369, 605) == GREY);
}

/* A cell of the selected animation, by its left top corner in the panel. */
#define OF_IT(x, y, side, thickness) in_drawer(outlined(x, y, side, side, thickness, SELECTION))
#define PLACES(words, x, y) in_drawer(written(words, x, y, 16, SELECTION))
#define NUMBER(words, x, y) in_drawer(see_through(written(words, x, y, 16, CYAN), 220))

/* The idle has the cells 1 and 2, and the bonk 2, 1 and 2 again. */
static void check_the_cells_are_numbered(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, KEYS(down), KEYS(down)};
    const char *const shows[] = {
        in_frame(2, NUMBER("3", 232, 69)),
        in_frame(2, NUMBER("4", 296, 69)),
        in_frame(2, OF_IT(102, 67, 64, 3)),
        in_frame(2, OF_IT(166, 67, 64, 3)),
        in_frame(2, PLACES("1", 107, 70)),
        in_frame(2, PLACES("2", 171, 70)),
        in_frame(6, PLACES("2", 107, 70)),
        in_frame(6, PLACES("1,3", 171, 70)),
        in_frame(2, in_drawer(see_through(filled(101, 67, 2, 64, CYAN), 220))),
        in_frame(2, in_drawer(see_through(filled(102, 130, 256, 2, CYAN), 220))),
    };
    const play how = tab_play(script, COUNT(script), 6, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, OF_IT(230, 67, 64, 3)));
}

/* Of 8 by 8 there are 16 cells. The size is the Palette tab's. */
static void check_the_cells_have_the_size_of_the_palette_tab(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {CLICK(610, 450), CLICK(610, 450), OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(6, OF_IT(102, 67, 32, 3)),
        in_frame(6, in_drawer(see_through(written("16", 328, 101, 8, CYAN), 220))),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 6, folder, COUNT(folder), shows, COUNT(shows)));
}

/* ---- Another place and another zoom --------------------------------------------------------- */

static const ludo_key key_w[] = {LUDO_KEY_W}, key_a[] = {LUDO_KEY_A}, key_s[] = {LUDO_KEY_S};
static const ludo_key key_d[] = {LUDO_KEY_D}, key_q[] = {LUDO_KEY_Q}, key_e[] = {LUDO_KEY_E};
static const ludo_key zero[] = {LUDO_KEY_DIGIT_0}, key_r[] = {LUDO_KEY_R}, key_b[] = {LUDO_KEY_B};
static const ludo_key space[] = {LUDO_KEY_SPACE};

static void check_keys_pan_and_zoom(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {
        OPEN_ANIMATION, KEYS(key_d) /* in 3: to the right */,
        KEYS(key_a),    KEYS(key_w),
        KEYS(key_s),    KEYS(key_e) /* in 11 */,
        KEYS(key_d),    KEYS(zero) /* in 15 */,
        KEYS(key_q),    {.frames = 18, .keys = key_d, .key_count = 1} /* to 36: 120 pixels */,
    };
    const char *const shows[] = {
        in_frame(3, OF_IT(95, 67, 64, 3)),   in_frame(5, OF_IT(102, 67, 64, 3)),
        in_frame(7, OF_IT(102, 74, 64, 3)),  in_frame(9, OF_IT(102, 67, 64, 3)),
        in_frame(11, OF_IT(102, 67, 72, 3)), in_frame(15, OF_IT(102, 67, 64, 3)),
        in_frame(17, OF_IT(102, 67, 56, 2)), in_frame(36, OF_IT(38, 67, 56, 2)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 36, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* The pixel under the mouse stays where it is. Half a pixel for each of the sheet's is the least.
 */
static void check_the_wheel_zooms(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {
        OPEN_ANIMATION,          ON(WHEEL, CELL(1), 1),
        ON(WHEEL, CELL(1), -1),  WHEEL(800, 569, 1) /* over the text */,
        ON(WHEEL, CELL(1), -30),
    };
    const char *const shows[] = {
        in_frame(3, OF_IT(98, 63, 72, 3)),
        in_frame(4, OF_IT(102, 67, 64, 3)),
        in_frame(5, OF_IT(102, 67, 64, 3)),
        in_frame(6, OF_IT(130, 95, 8, 2)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 6, folder, COUNT(folder), shows, COUNT(shows)));
}

/* A frame of a drag with this button, in which the mouse goes by so much. */
#define MOVE(button, mx, my, x, y)                                                                 \
    {                                                                                              \
        .frames = 1, .pointer = { AT(x, y), .motion = {(mx), (my)}, .down = 1u << (button) }       \
    }
#define MOVE_WITH(list, mx, my, x, y)                                                              \
    {                                                                                              \
        .frames = 1, .keys = (list), .key_count = COUNT(list), .pointer = {                        \
            AT(x, y),                                                                              \
            .motion = {(mx), (my)},                                                                \
            .down = 1u << LUDO_POINTER_LEFT                                                        \
        }                                                                                          \
    }

/* With the middle button, and with Space and the left one, which adds nothing then. It goes on
   outside the panel, and does not begin there. */
static void check_drags_pan(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {
        OPEN_ANIMATION,
        MOVE(LUDO_POINTER_MIDDLE, 0, 0, 369, 569),
        MOVE(LUDO_POINTER_MIDDLE, 10, 5, 379, 574) /* in 4 */,
        MOVE(LUDO_POINTER_MIDDLE, 10, 5, 900, 300) /* in 5 */,
        POINT(900, 300),
        MOVE(LUDO_POINTER_MIDDLE, 0, 0, 900, 300),
        MOVE(LUDO_POINTER_MIDDLE, 10, 5, 379, 574) /* in 8 */,
        POINT(369, 569),
        MOVE_WITH(space, 0, 0, 369, 569),
        MOVE_WITH(space, -20, -10, 349, 559) /* in 11 */,
        POINT(349, 559),
    };
    const char *const shows[] = {
        in_frame(4, OF_IT(112, 72, 64, 3)),
        in_frame(5, OF_IT(122, 77, 64, 3)),
        in_frame(8, OF_IT(122, 77, 64, 3)),
        in_frame(11, OF_IT(102, 67, 64, 3)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 14, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* At 20 pixels for each of the sheet's it is larger than the panel on all sides. */
static void check_nothing_is_drawn_outside_the_panel(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, ON(WHEEL, CELL(2), 40)};
    const char *const shows[] = {in_frame(3, OF_IT(-282, -61, 320, 15))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 3, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(236, 560) == DARK_BLUE && pixel_at(693, 560) == RED);
    LUDO_CHECK(pixel_at(234, 560) == BACK && pixel_at(700, 560) == BACK);
    LUDO_CHECK(pixel_at(400, 469) == BACK && pixel_at(400, 669) == BACK);
}

static void check_the_numbers_and_the_ground_change(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held hidden[] = {OPEN_ANIMATION, KEYS(key_r), KEYS(key_r)};
    const char *const shows[] = {in_frame(2, NUMBER("3", 232, 69)),
                                 in_frame(3, OF_IT(102, 67, 64, 3)),
                                 in_frame(5, NUMBER("3", 232, 69))};
    const play how = tab_play(hidden, COUNT(hidden), 5, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(3, NUMBER("3", 232, 69))));
    static const held ground[] = {OPEN_ANIMATION, KEYS(key_b), KEYS(key_b), KEYS(key_b)};
    static const uint32_t colours[] = {GREY, BLACK, WHITE, GREY};
    for (unsigned i = 0; i < COUNT(colours); i++) {
        LUDO_CHECK(tab_plays(ground, COUNT(ground), 2 + 2 * i, folder, COUNT(folder), NULL, 0));
        LUDO_CHECK(pixel_at(245, 480) == colours[i]);
    }
}

/* ---- Adding animation frames ---------------------------------------------------------------- */

/* Plays over the cat, and the last file that was written has this part, after so many writes. */
static bool writes(const held *script, size_t script_count, unsigned frames, const char *part,
                   size_t count) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    if (!tab_plays(script, script_count, frames, folder, COUNT(folder), NULL, 0)) {
        return false;
    }
    if (strstr(left_behind.animation, part) == NULL || left_behind.writes != count) {
        (void)fprintf(stderr, "after %u writes the file is\n%s", (unsigned)left_behind.writes,
                      left_behind.animation);
        return false;
    }
    return true;
}

#define WRITES(script, frames, part, count)                                                        \
    LUDO_CHECK(writes(script, COUNT(script), frames, part, count))

#define IDLE_1 "= {\n  { sprite = 1, ms = 1200 },\n"
#define IDLE_2 "  { sprite = 2, ms = 150 },\n"
#define WALK_1 "  { sprite = 1, ms = 150, event = \"step\" },\n"
#define NEW(sprite) "  { sprite = " sprite ", ms = 150 },\n"

/* A frame of a drag across cells. */
#define ACROSS(i) ON(PRESS, CELL(i))
#define END_ON(i) ON(POINT, CELL(i))

/* It lasts as long as the last one of its row, and the next one goes after it. */
static void check_a_click_adds_a_frame(void) {
    static const held one[] = {OPEN_ANIMATION, ON(CLICK, CELL(3))};
    WRITES(one, 5, IDLE_1 IDLE_2 NEW("3") WALK_1, 1);
    LUDO_CHECK(strstr(left_behind.animation, "\"idle\", first = 0, count = 3") != NULL);
    LUDO_CHECK(strstr(left_behind.animation, "\"walk\", first = 3, count = 2") != NULL);
    static const held two[] = {OPEN_ANIMATION, ON(CLICK, CELL(3)), ON(CLICK, CELL(4))};
    WRITES(two, 7, IDLE_1 IDLE_2 NEW("3") NEW("4") WALK_1, 2);
    static const held between[] = {OPEN_ANIMATION, CLICK(500, 265), ON(CLICK, CELL(3)),
                                   ON(CLICK, CELL(4))};
    WRITES(between, 9, IDLE_1 NEW("3") NEW("4") IDLE_2 WALK_1, 2);
}

/* All that are crossed, in the order of the drag, which can end outside the sheet. It is one step
   of undo and one write. */
static void check_a_drag_adds_frames(void) {
    static const held back[] = {OPEN_ANIMATION, ACROSS(4), ACROSS(3), ACROSS(2), END_ON(2)};
    WRITES(back, 7, IDLE_1 IDLE_2 NEW("4") NEW("3") NEW("2") WALK_1, 1);
    static const held far[] = {OPEN_ANIMATION, ACROSS(3), PRESS(900, 200), POINT(900, 200)};
    WRITES(far, 6, IDLE_1 IDLE_2 NEW("3") NEW("4") WALK_1, 1);
    static const held undone[] = {OPEN_ANIMATION, ACROSS(4), ACROSS(2), END_ON(2), KEYS(undo)};
    WRITES(undone, 8, IDLE_1 IDLE_2 WALK_1, 2);
    LUDO_CHECK(strcmp(left_behind.animation, cat()) == 0);
    /* The box of the drag, before it ends. */
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    const char *const shows[] = {
        in_frame(3, in_drawer(outlined(294, 67, 64, 64, 3, ACCENT))),
        in_frame(4, in_drawer(outlined(230, 67, 128, 64, 3, ACCENT))),
    };
    LUDO_CHECK(tab_plays(back, COUNT(back), 4, folder, COUNT(folder), shows, COUNT(shows)));
}

/* What is pressed beside the cells, or let go over them, is no cell. */
static void check_a_press_beside_the_cells_adds_nothing(void) {
    static const held script[] = {OPEN_ANIMATION, CLICK(250, 480), ON(PRESS, AT_SHEET(20, 20)),
                                  ACROSS(2),      END_ON(2),       PRESS(800, 569),
                                  ACROSS(2),      END_ON(2)};
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    LUDO_CHECK(tab_plays(script, COUNT(script), 12, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(left_behind.writes == 0);
}

/* A sheet of two columns and two rows: a drag from the last cell to the first goes back through
   both rows. */
static void check_a_drag_goes_row_by_row(void) {
    static char picture[2048] = PICTURE;
    for (unsigned y = 0; y < 32; y++) {
        (void)strcat(picture, y < 16 ? "bbbbbbbbbbbbbbbbhhhhhhhhhhhhhhhh\n"
                                     : "rrrrrrrrrrrrrrrrpppppppppppppppp\n");
    }
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, PNG("sprites.png", picture)};
    /* It is 128 by 128 from 401, 505 on. */
    static const held script[] = {OPEN_ANIMATION, PRESS(500, 600), PRESS(420, 520),
                                  POINT(420, 520)};
    LUDO_CHECK(tab_plays(script, COUNT(script), 6, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(strstr(left_behind.animation, IDLE_2 NEW("4") NEW("3") NEW("2") NEW("1") WALK_1) !=
               NULL);
}

static void check_an_empty_row_begins_with_100_ms(void) {
    static const file_change folder[] = {
        THE_ANIM_LIBRARY,
        SPRITES,
        {.path = "animations/a.ludo",
         .text = "use \"anim\"\npub const ANIMATIONS: [1]anim.Animation = {\n"
                 "  { name = \"a\", first = 0, count = 0 },\n}\n"
                 "pub const FRAMES: [0]anim.AnimationFrame = {}\n"}};
    static const held script[] = {OPEN_ANIMATION, ACROSS(2), ACROSS(3), END_ON(3)};
    LUDO_CHECK(tab_plays(script, COUNT(script), 6, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(strstr(left_behind.animation,
                      "[2]anim.AnimationFrame = {\n  { sprite = 2, ms = 100 },\n"
                      "  { sprite = 3, ms = 100 },\n}") != NULL);
}

static void check_what_adds_nothing_is_told(void) {
    static const held script[] = {OPEN_ANIMATION, ACROSS(2), ACROSS(3), END_ON(3)};
    static const file_change none[] = {
        THE_ANIM_LIBRARY,
        SPRITES,
        {.path = "animations/a.ludo",
         .text = "use \"anim\"\npub const ANIMATIONS: [0]anim.Animation = {}\n"
                 "pub const FRAMES: [0]anim.AnimationFrame = {}\n"}};
    const char *const no_animation[] = {
        in_frame(3, SAID("This file has no animation to add animation")),
        in_frame(3, SAID_BELOW("frames to."))};
    LUDO_CHECK(
        tab_plays(script, COUNT(script), 6, none, COUNT(none), no_animation, COUNT(no_animation)));
    LUDO_CHECK(left_behind.writes == 0);

    static const file_change strange[] = {
        THE_ANIM_LIBRARY, SPRITES, {.path = "animations/a.ludo", .text = "?\n"}};
    const char *const read_only[] = {
        in_frame(3, SAID("animations/a.ludo is read-only. Nothing can be"))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 6, strange, COUNT(strange), read_only, 1));
    LUDO_CHECK(pixel_at(CELL(3)) == RED); /* it is shown beside such a file too */

    /* There is room for 1024. */
    static char full[65536];
    size_t used = (size_t)snprintf(full, sizeof full,
                                   "use \"anim\"\npub const ANIMATIONS: [1]anim.Animation = {\n"
                                   "  { name = \"a\", first = 0, count = 1023 },\n}\n"
                                   "pub const FRAMES: [1023]anim.AnimationFrame = {\n");
    for (unsigned i = 0; i < 1023; i++) {
        used += (size_t)snprintf(full + used, sizeof full - used, "  { sprite = 1, ms = 9 },\n");
    }
    (void)snprintf(full + used, sizeof full - used, "}\n");
    const file_change many[] = {
        THE_ANIM_LIBRARY, SPRITES, {.path = "animations/a.ludo", .text = full}};
    const char *const no_room[] = {
        in_frame(5, SAID("The tools have room for 1024 animation frames in"))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 6, many, COUNT(many), no_room, 1));
    LUDO_CHECK(left_behind.writes == 0);
}

/* ---- What other programs do ----------------------------------------------------------------- */

#define TWO_ROW "rrrrrrrrrrrrrrrrpppppppppppppppp\n"
#define TWO_ROWS TWO_ROW TWO_ROW TWO_ROW TWO_ROW
#define TWO_SPRITES PICTURE TWO_ROWS TWO_ROWS TWO_ROWS TWO_ROWS

/* A new sheet with two cells, where the idle has the third one too. */
static void check_a_new_sheet_keeps_its_place(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.frame = 20, .path = "sprites.png", .text = TWO_SPRITES}};
    static const held script[] = {OPEN_ANIMATION,     KEYS(key_e), KEYS(key_d),
                                  ON(CLICK, CELL(3)), WAIT(70),    ON(CLICK, CELL(1))};
    const char *const shows[] = {
        in_frame(8, OF_IT(95, 67, 72, 3)),
        in_frame(61, OF_IT(95, 67, 72, 3)),
        in_frame(61, in_drawer(written("the sheet has no sprite 3 for idle", 4, 186, 8, DANGER))),
        in_frame(61, written("2 150", 1071, 264, 8, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 82, folder, COUNT(folder), shows, 3));
    LUDO_CHECK(pixel_at(369, 569) == RED && pixel_at(520, 569) == GREY);
    LUDO_CHECK(left_behind.writes == 2);
    LUDO_CHECK(strstr(left_behind.animation, IDLE_2 NEW("3") NEW("1")) != NULL);
}

/* The file on the disk wins over a drag, and what is let go then adds nothing. Nor does a drag from
   a cell that is gone. */
static void check_a_change_from_outside_ends_a_drag(void) {
    static const held script[] = {
        OPEN_ANIMATION,
        WAIT(20),
        {.frames = 60, .pointer = {ON(AT, CELL(4)), .down = 1u << LUDO_POINTER_LEFT}},
        END_ON(4),
    };
    const file_change file[] = {
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 40, .path = "animations/cat.ludo", .text = cat_with("1200", "900")}};
    const char *const shows[] = {
        in_frame(61, SAID_BELOW("program and was read again. Your unfinished"))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 90, file, COUNT(file), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
    const file_change sheet[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.frame = 40, .path = "sprites.png", .text = TWO_SPRITES}};
    LUDO_CHECK(tab_plays(script, COUNT(script), 90, sheet, COUNT(sheet), NULL, 0));
    LUDO_CHECK(left_behind.writes == 0);
    const file_change gone[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.frame = 40, .path = "sprites.png"}};
    LUDO_CHECK(tab_plays(script, COUNT(script), 90, gone, COUNT(gone), NULL, 0));
    LUDO_CHECK(left_behind.writes == 0);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_sheet_is_shown();
    check_the_cells_are_numbered();
    check_the_cells_have_the_size_of_the_palette_tab();
    check_keys_pan_and_zoom();
    check_the_wheel_zooms();
    check_drags_pan();
    check_nothing_is_drawn_outside_the_panel();
    check_the_numbers_and_the_ground_change();
    check_a_click_adds_a_frame();
    check_a_drag_adds_frames();
    check_a_press_beside_the_cells_adds_nothing();
    check_a_drag_goes_row_by_row();
    check_an_empty_row_begins_with_100_ms();
    check_what_adds_nothing_is_told();
    check_a_new_sheet_keeps_its_place();
    check_a_change_from_outside_ends_a_drag();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
