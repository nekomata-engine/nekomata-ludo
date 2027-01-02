/* The parts of the Animation tab beside each other: what is done to the blocks, to the sprite sheet
   or to a name is not heard by another. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

#define SPRITES PNG("sprites.png", FOUR_SPRITES)
/* The middle of a cell of the sheet, and the idle's first block. */
#define CELL(i) 369 + 64 * ((i) - 1), 569
#define BLOCK 500, 265
#define RENAME_FILE 125, 621

#define OF_IT(x, y, side, thickness) in_drawer(outlined(x, y, side, side, thickness, SELECTION))
#define FILE_FIELD outlined(30, 606, 350, 30, 1, ACCENT)

static const ludo_key backspace[] = {LUDO_KEY_BACKSPACE};
static const ludo_key letter_w[] = {LUDO_KEY_W};
static const ludo_key letter_e[] = {LUDO_KEY_E};
static const ludo_key escape[] = {LUDO_KEY_ESCAPE};

/* The file's name lies over the sheet, whose cells are below it at this zoom. Neither the keys nor
   a click there reach the sheet or the selected block. */
static void check_a_file_name_has_the_keys_and_its_place(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {
        OPEN_ANIMATION,
        ON(CLICK, BLOCK),
        ON(WHEEL, CELL(1), 8) /* 5 */,
        ON(CLICK, RENAME_FILE) /* 7 */,
        KEYS(backspace),
        KEYS(letter_w),
        KEYS(letter_e),
        CLICK(340, 621) /* 15 */,
        KEYS(escape),
        WAIT(2),
    };
    const char *const shows[] = {
        in_frame(5, OF_IT(70, 35, 128, 6)),
        in_frame(7, FILE_FIELD),
        in_frame(15, FILE_FIELD),
        in_frame(15, OF_IT(70, 35, 128, 6)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 18, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* A press on a cell closes an event's name, which is not entered, and adds the cell after its
 * block. */
static void check_a_cell_is_added_while_an_event_is_named(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, BLOCK),   ON(CLICK, BLOCK),
                                  TYPE("meow"),   ON(CLICK, CELL(3)), WAIT(2)};
    LUDO_CHECK(tab_plays(script, COUNT(script), 11, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.animation, "meow") == NULL);
    LUDO_CHECK(strstr(left_behind.animation, "{ sprite = 1, ms = 1200 },\n  { sprite = 3, ms = ") !=
               NULL);
}

/* While cells are dragged across, no key takes the selected block away. */
static void check_no_block_is_deleted_during_a_drag_across_cells(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {
        OPEN_ANIMATION,
        ON(CLICK, BLOCK),
        ON(PRESS, CELL(3)),
        {.frames = 1,
         .keys = backspace,
         .key_count = COUNT(backspace),
         .pointer = {ON(AT, CELL(4)), .down = 1u << LUDO_POINTER_LEFT}},
        ON(POINT, CELL(4)),
        WAIT(2),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 9, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strstr(left_behind.animation, "{ sprite = 1, ms = 1200 },\n  { sprite = 3, ms = ") !=
               NULL);
}

/* A block that is let go over the sheet adds no cell. */
static void check_a_block_let_go_over_the_sheet_adds_nothing(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, ON(PRESS, BLOCK), PRESS(500, 569),
                                  POINT(500, 569), WAIT(2)};
    LUDO_CHECK(tab_plays(script, COUNT(script), 7, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(left_behind.writes == 0);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_file_name_has_the_keys_and_its_place();
    check_a_cell_is_added_while_an_event_is_named();
    check_no_block_is_deleted_during_a_drag_across_cells();
    check_a_block_let_go_over_the_sheet_adds_nothing();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
