/* Whole animations are changed in the Animation tab: each change, its undo, and what is written.
   ludo checks each file that is written here (tools_play.h). */
#include "test.h"
#include "tools_play.h"

#include <string.h>

#define SPRITES PNG("sprites.png", FOUR_SPRITES)
#define FILE_OF(words) {.path = "animations/cat.ludo", .text = (words)}

static const ludo_key escape[] = {LUDO_KEY_ESCAPE};
static const ludo_key down[] = {LUDO_KEY_DOWN};

/* The buttons of the row at `i`, from 0, and the one that adds an animation there. */
#define ROW(i) (240 + 44 * (i))
#define MODE(i) 263, ROW(i) + 31
#define REN(i) 301, ROW(i) + 31
#define DUP(i) 334, ROW(i) + 31
#define DEL(i) 367, ROW(i) + 31
#define ADD(i) 330, ROW(i) + 20
/* Those beside the band. */
#define UNDO 780, 143
#define REVERSE 905, 143
#define EVEN_OUT 860, 207

/* A row's name, which is bright where the row is selected. */
#define NAME(words, i) written(words, 243, ROW(i) + 4, 16, DIM)
#define SELECTED(words, i) written(words, 243, ROW(i) + 4, 16, TEXT)
#define MODE_IS(words, i) written(words, 247, ROW(i) + 27, 8, TEXT)
/* The field over a name, and what is at its right. */
#define FIELD(i) outlined(237, ROW(i) + 2, 250, 38, 1, ACCENT)
#define REFUSED(words, i) written(words, 495, ROW(i) + 17, 8, DANGER)
#define INTRO(words) written(words, 30, 99, 16, DIM)
#define NOT_SAVED written("not saved", 890, 99, 16, DANGER)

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

/* ---- Each change --------------------------------------------------------------------------- */

static void check_the_mode_is_switched(void) {
    static const held once[] = {OPEN_ANIMATION, ON(CLICK, MODE(1))};
    static const held back[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)), ON(CLICK, MODE(1)),
                                ON(CLICK, MODE(2)), KEYS(undo)};
    const char *const shows[] = {
        in_frame(2, MODE_IS("loop", 1)),
        in_frame(4, MODE_IS("once", 1)),
        in_frame(4, SELECTED("walk", 1)),
        /* The text is the file's. */
        in_frame(4, written("  { name = \"walk\", mode = anim.Mode.once, first = 2, count = 2 },",
                            711, 585, 8, DIM)),
    };
    CAT_PLAYS(once, 5, shows, cat_with("\"walk\", first", "\"walk\", mode = anim.Mode.once, first"),
              1);
    CAT_PLAYS(back, 10, shows, cat(), 4);
}

/* The new one is empty and selected, and both ways of undo take it back. */
static void check_an_animation_is_added(void) {
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, ADD(3)), TYPE("hop"), KEYS(enter),
                                  WAIT(1)};
    static const held by_key[] = {OPEN_ANIMATION, ON(CLICK, ADD(3)), TYPE("hop"),
                                  KEYS(enter),    WAIT(1),           KEYS(undo)};
    static const held by_button[] = {OPEN_ANIMATION, ON(CLICK, ADD(3)), TYPE("hop"),
                                     KEYS(enter),    WAIT(1),           ON(CLICK, UNDO)};
    static char file[8192];
    (void)snprintf(file, sizeof file, "%s",
                   cat_with("usize = 2\n", "usize = 2\npub const HOP: usize = 3\n"));
    const char *const shows[] = {
        in_frame(2, written("+ Add", 290, 385, 16, TEXT)),
        in_frame(4, written("animation name", 253, 385, 16, MUTED)),
        in_frame(4, written("Enter: add  Esc: cancel", 491, 389, 8, DIM)),
        in_frame(2, written("Undo", 750, 135, 16, MUTED)),
        in_frame(6, SELECTED("hop", 3)),
        in_frame(6, written("+ Add", 290, 429, 16, TEXT)),
        in_frame(6, written("no animation frames", 988, 203, 8, DIM)),
        in_frame(6, written("Undo", 750, 135, 16, TEXT)),
        in_frame(6, INTRO("4 animations in animations/cat.ludo")),
    };
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    LUDO_CHECK(tab_plays(script, COUNT(script), 8, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(strstr(left_behind.animation, "pub const HOP: usize = 3\n") != NULL);
    LUDO_CHECK(strstr(left_behind.animation, "ANIMATIONS: [4]anim.Animation") != NULL);
    LUDO_CHECK(strstr(left_behind.animation, "  { name = \"hop\", first = 7, count = 0 },\n}") !=
               NULL);
    const char *const gone[] = {in_frame(9, SELECTED("idle", 0))};
    CAT_PLAYS(by_key, 10, gone, cat(), 2);
    const char *const gone_too[] = {in_frame(10, SELECTED("idle", 0))};
    CAT_PLAYS(by_button, 11, gone_too, cat(), 2);
}

/* The field has the whole name selected. The game's code has the old constant still, and nothing
   but the file is written. */
static void check_an_animation_is_renamed(void) {
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, REN(1)), TYPE("stroll"), KEYS(enter)};
    static const held same[] = {OPEN_ANIMATION, ON(CLICK, REN(1)), KEYS(enter), WAIT(1)};
    static const held left_be[] = {OPEN_ANIMATION, ON(CLICK, REN(1)), TYPE("stroll"), KEYS(escape)};
    static char file[8192];
    const char *const at = cat_with("pub const WALK", "pub const STROLL");
    const char *const name = strstr(at, "\"walk\"");
    (void)snprintf(file, sizeof file, "%.*s\"stroll\"%s", (int)(name - at), at, name + 6);
    const char *const shows[] = {
        in_frame(4, FIELD(1)),
        in_frame(4, written("Enter: rename  Esc: cancel", 495, 301, 8, DIM)),
        in_frame(6, SELECTED("stroll", 1)),
    };
    CAT_PLAYS(script, 8, shows, file, 1);
    const char *const still[] = {in_frame(4, FIELD(1)), in_frame(6, SELECTED("walk", 1))};
    CAT_PLAYS(same, 8, still, "", 0);
    CAT_PLAYS(left_be, 8, still, "", 0);
}

/* The copy is after the one that it is of, and has its frames and their events. Escape keeps the
   name that it got, and a copy of it is counted on. */
static void check_an_animation_is_duplicated(void) {
    static const held script[] = {OPEN_ANIMATION,   ON(CLICK, DUP(1)) /* let go in 4 */,
                                  KEYS(escape),     ON(CLICK, DUP(1)) /* 8 */,
                                  TYPE("run"),      KEYS(enter) /* 10 */,
                                  ON(CLICK, DUP(2)) /* let go in 13 */};
    const char *const shows[] = {
        in_frame(4, FIELD(2)),
        in_frame(4, written("walk_copy", 245, 341, 16, 0x1e1e1e)),
        in_frame(5, SELECTED("walk_copy", 2)),
        in_frame(5, NAME("bonk", 3)),
        in_frame(8, written("walk_copy_2", 245, 341, 16, 0x1e1e1e)),
        in_frame(10, SELECTED("run", 2)),
        in_frame(10, NAME("walk_copy", 3)),
        in_frame(13, written("run_copy", 245, 385, 16, 0x1e1e1e)),
    };
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    LUDO_CHECK(tab_plays(script, COUNT(script), 14, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 4);
    LUDO_CHECK(strstr(left_behind.animation, "  { name = \"walk\", first = 2, count = 2 },\n"
                                             "  { name = \"run\", first = 4, count = 2 },\n"
                                             "  { name = \"run_copy\", first = 6, count = 2 },\n"
                                             "  { name = \"walk_copy\", first = 8, count = 2 },\n"
                                             "  { name = \"bonk\", mode = anim.Mode.once, first = "
                                             "10, count = 3 },\n") != NULL);
    /* One step for each. */
    static const held undone[] = {OPEN_ANIMATION, ON(CLICK, DUP(1)), KEYS(escape), KEYS(undo)};
    const char *const again[] = {in_frame(7, SELECTED("walk", 1)), in_frame(7, NAME("bonk", 2))};
    CAT_PLAYS(undone, 9, again, cat(), 2);
}

static void check_an_animation_is_deleted(void) {
    static const held script[] = {
        OPEN_ANIMATION,     ON(CLICK, DEL(0)), ON(CLICK, DEL(1)) /* 6 */, ON(CLICK, DEL(0)) /* 8 */,
        KEYS(undo) /* 9 */, KEYS(undo) /* 11 */};
    const char *const shows[] = {
        in_frame(2, written("del", 355, 267, 8, DANGER)),
        in_frame(4, SELECTED("walk", 0)),
        in_frame(4, NAME("bonk", 1)),
        in_frame(6, SELECTED("walk", 0)),
        in_frame(6, written("del", 355, 267, 8, MUTED)),
        in_frame(8, SAID("A file keeps one animation at least.")),
        in_frame(8, SELECTED("walk", 0)),
        in_frame(9, SELECTED("bonk", 1)),
        in_frame(11, SELECTED("idle", 0)),
    };
    CAT_PLAYS(script, 12, shows, cat(), 4);
}

static void check_the_frames_are_reversed(void) {
    static const held script[] = {OPEN_ANIMATION, CLICK(300, 335), ON(CLICK, REVERSE)};
    static const held undone[] = {OPEN_ANIMATION, CLICK(300, 335), ON(CLICK, REVERSE), KEYS(undo)};
    static char file[8192];
    const char *const whole = cat();
    const char *const at = strstr(whole, "  { sprite = 2, ms = 80, event");
    (void)snprintf(file, sizeof file,
                   "%.*s  { sprite = 2, ms = 400 },\n  { sprite = 1, ms = 80 },\n"
                   "  { sprite = 2, ms = 80, event = \"bonk\" },\n}\n",
                   (int)(at - whole), whole);
    const char *const shows[] = {in_frame(6, written("bonk", 674, 330, 8, ACCENT))};
    CAT_PLAYS(script, 7, shows, file, 1);
    CAT_PLAYS(undone, 9, shows, cat(), 2);
}

/* Eight is chosen at first. */
static void check_the_times_are_evened_out(void) {
    static const held scripts[][4] = {{CLICK(760, 175), ON(CLICK, EVEN_OUT)},
                                      {CLICK(806, 175), ON(CLICK, EVEN_OUT)},
                                      {CLICK(852, 175), ON(CLICK, EVEN_OUT)},
                                      {CLICK(898, 175), ON(CLICK, EVEN_OUT)},
                                      {WAIT(1), WAIT(1), ON(CLICK, EVEN_OUT)}};
    static const char *const ms[] = {"167", "125", "83", "42", "125"};
    for (size_t i = 0; i < COUNT(scripts); i++) {
        held script[6] = {OPEN_ANIMATION};
        memcpy(script + 2, scripts[i], sizeof scripts[i]);
        char lines[128];
        (void)snprintf(lines, sizeof lines,
                       "  { sprite = 1, ms = %s },\n  { sprite = 2, ms = %s },\n"
                       "  { sprite = 1, ms = 150, event",
                       ms[i], ms[i]);
        const char *const shows[] = {in_frame(2, filled(784, 162, 44, 26, ACCENT))};
        CAT_PLAYS(script, 7, shows,
                  cat_with("  { sprite = 1, ms = 1200 },\n  { sprite = 2, ms = 150 },\n"
                           "  { sprite = 1, ms = 150, event",
                           lines),
                  1);
    }
}

/* ---- Names that are refused ---------------------------------------------------------------------
 */

/* A letter that cannot be is not taken, and a name that cannot be has its reason as soon as it is
   there. Enter does nothing then. */
static void check_a_name_is_refused_as_it_is_typed(void) {
    static const held script[] = {
        OPEN_ANIMATION, ON(CLICK, REN(1)), TYPE("W") /* 5 */, TYPE("idle") /* 6 */,
        KEYS(enter),    TYPE("s") /* 9 */, KEYS(enter),
    };
    const char *const shows[] = {
        in_frame(5, REFUSED("a name has only small letters, digits and _", 1)),
        in_frame(6, REFUSED("another animation has this name", 1)),
        in_frame(7, REFUSED("another animation has this name", 1)),
        in_frame(9, written("Enter: rename  Esc: cancel", 495, 301, 8, DIM)),
        in_frame(10, SELECTED("idles", 1)),
    };
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    LUDO_CHECK(tab_plays(script, COUNT(script), 12, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
    static const held clash[] = {OPEN_ANIMATION, ON(CLICK, ADD(3)), KEYS(enter) /* 5 */,
                                 TYPE("step_event") /* 7 */, KEYS(enter)};
    const char *const said[] = {
        in_frame(5, written("a name has a letter at least", 491, 389, 8, DANGER)),
        in_frame(7,
                 written("an animation event has the constant of this name", 491, 389, 8, DANGER)),
        in_frame(8, written("step_event", 249, 385, 16, TEXT)),
    };
    CAT_PLAYS(clash, 9, said, "", 0);
}

/* ---- The rows
 * ------------------------------------------------------------------------------------ */

/* The last row brings the one to add into view, and so does a new one. After a deletion no place is
   left empty. */
static void check_the_rows_follow_the_changes(void) {
    static const held script[] = {
        OPEN_ANIMATION,       ON(CLICK, ADD(3)) /* 4 */,  TYPE("a"),
        KEYS(enter) /* 6 */,  ON(CLICK, ADD(4)) /* 9 */,  TYPE("b"),
        KEYS(enter) /* 11 */, ON(CLICK, DEL(3)) /* 14 */, KEYS(undo) /* 15 */};
    const char *const shows[] = {
        in_frame(6, NAME("idle", 0)),
        in_frame(6, written("+ Add", 290, 429, 16, TEXT)),
        in_frame(11, NAME("walk", 0)),
        in_frame(11, SELECTED("b", 3)),
        in_frame(11, written("+ Add", 290, 429, 16, TEXT)),
        in_frame(14, NAME("idle", 0)),
        in_frame(14, SELECTED("a", 3)),
        in_frame(14, written("+ Add", 290, 429, 16, TEXT)),
        in_frame(15, NAME("walk", 0)),
        in_frame(15, SELECTED("b", 3)),
    };
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    LUDO_CHECK(tab_plays(script, COUNT(script), 16, folder, COUNT(folder), shows, COUNT(shows)));
}

/* A press on a block selects it with its row. One on the name leaves it, and one beside the blocks
   or on another row takes the selection away. */
static void check_a_block_is_selected(void) {
    static const held script[] = {OPEN_ANIMATION,           CLICK(520, 310) /* pressed in 3 */,
                                  CLICK(300, 292) /* 5 */,  CLICK(1100, 310) /* 7 */,
                                  CLICK(440, 300) /* 9 */,  CLICK(300, 250) /* 11 */,
                                  CLICK(440, 300) /* 13 */, KEYS(down) /* 15 */};
    const char *const second = filled(500, 296, 74, 28, SELECTION);
    const char *const first = filled(425, 296, 74, 28, SELECTION);
    const char *const shows[] = {
        in_frame(3, second),
        in_frame(3, written("2 150", 528, 306, 8, 0x1e1e1e)),
        in_frame(3, SELECTED("walk", 1)),
        in_frame(6, second),
        in_frame(7, filled(500, 296, 74, 28, SURFACE)),
        in_frame(9, first),
        in_frame(11, filled(425, 296, 74, 28, SURFACE)),
        in_frame(13, first),
        in_frame(15, filled(425, 296, 74, 28, SURFACE)),
    };
    CAT_PLAYS(script, 16, shows, "", 0);
}

/* ---- The file
 * ------------------------------------------------------------------------------------- */

static void check_an_empty_file_gets_its_first_animation(void) {
    static const file_change folder[] = {
        THE_ANIM_LIBRARY,
        {.path = "animations/new.ludo",
         .text = "use \"anim\"\npub const ANIMATIONS: [0]anim.Animation = {}\n"
                 "pub const FRAMES: [0]anim.AnimationFrame = {}\n"}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, REVERSE),         ON(CLICK, EVEN_OUT),
                                  KEYS(down),     ON(CLICK, ADD(0)) /* 10 */, TYPE("idle"),
                                  KEYS(enter)};
    const char *const shows[] = {in_frame(2, written("+ Add", 290, 253, 16, TEXT)),
                                 in_frame(12, SELECTED("idle", 0))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 14, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strcmp(left_behind.animation,
                      "use \"anim\"\n\npub const IDLE: usize = 0\n\n"
                      "pub const ANIMATIONS: [1]anim.Animation = {\n"
                      "  { name = \"idle\", first = 0, count = 0 },\n}\n\n"
                      "pub const FRAMES: [0]anim.AnimationFrame = {}\n") == 0);
}

/* A frame looks at the folder when it is the first of a second: 61. */
static void check_an_edit_from_outside_drops_a_name(void) {
    const file_change folder[] = {
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 30, .path = "animations/cat.ludo", .text = cat_with("ms = 1200", "ms = 1300")}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, REN(1)), TYPE("run"), WAIT(56),
                                  KEYS(enter)};
    const char *const shows[] = {
        in_frame(60, FIELD(1)),
        in_frame(61, SAID("animations/cat.ludo was changed by another")),
        in_frame(61, SAID_BELOW("program and was read again. Your unfinished")),
        in_frame(61, SELECTED("walk", 1)),
    };
    const play how =
        tab_play(script, COUNT(script), 64, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(61, FIELD(1))));
    LUDO_CHECK(left_behind.writes == 0);
}

/* The edit comes before the change and was not seen yet. Nothing is written over it, and there is
   nothing to take back. */
static void check_an_edit_just_before_a_change_wins(void) {
    const file_change folder[] = {
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 3, .path = "animations/cat.ludo", .text = cat_with("ms = 1200", "ms = 1300")}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)), KEYS(undo)};
    const char *const shows[] = {
        in_frame(4, SAID("animations/cat.ludo was changed by another")),
        in_frame(4, SAID_BELOW("program and was read again. Your unfinished")),
        in_frame(4, MODE_IS("loop", 1)),
        in_frame(4, written("1 1300ms", 453, 262, 8, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 7, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* The neighbour opens in the same frame. */
static void check_a_change_of_a_file_that_is_gone(void) {
    const file_change folder[] = {CAT,
                                  THE_ANIM_LIBRARY,
                                  SPRITES,
                                  {.path = "animations/dog.ludo", .text = cat()},
                                  {.frame = 3, .path = "animations/cat.ludo"}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)), WAIT(60)};
    const char *const shows[] = {
        in_frame(4, INTRO("3 animations in animations/dog.ludo")),
        in_frame(4, MODE_IS("loop", 1)),
        in_frame(4, SAID("animations/cat.ludo was deleted by another")),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 64, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* It says so until the next change, which writes the whole file. */
static void check_a_write_that_fails_is_told(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.failing_writes = LUDO_FILE_FAILED}, {.frame = 7}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)), WAIT(4),
                                  ON(CLICK, MODE(0)) /* 10 */};
    const char *const shows[] = {
        in_frame(4, NOT_SAVED),
        in_frame(4, MODE_IS("once", 1)),
        in_frame(9, NOT_SAVED),
    };
    const play how =
        tab_play(script, COUNT(script), 12, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(10, NOT_SAVED)));
    LUDO_CHECK(left_behind.writes == 2);
    LUDO_CHECK(strstr(left_behind.animation, "\"idle\", mode = anim.Mode.once") != NULL);
    LUDO_CHECK(strstr(left_behind.animation, "\"walk\", mode = anim.Mode.once") != NULL);
}

/* No field opens, and nothing changes. */
static void check_a_file_that_cannot_be_read_is_not_changed(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.frame = 30, .failing = LUDO_FILE_FAILED}};
    static const held script[] = {OPEN_ANIMATION,      WAIT(60),
                                  ON(CLICK, MODE(1)),  ON(CLICK, REN(1)),
                                  ON(CLICK, EVEN_OUT), ON(CLICK, ADD(3))};
    const char *const shows[] = {
        in_frame(64, SAID("animations/cat.ludo is read-only. Nothing can be")),
        in_frame(70, MODE_IS("loop", 1)),
        in_frame(70, SELECTED("walk", 1)),
        in_frame(70, written("+ Add", 290, 385, 16, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 71, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

/* Both keys in one frame. */
static void check_a_change_is_saved_before_another_file_opens(void) {
    static const ludo_key both[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z, LUDO_KEY_PAGE_DOWN};
    static const ludo_key page_up[] = {LUDO_KEY_PAGE_UP};
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.path = "animations/dog.ludo", .text = cat()}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)), KEYS(both) /* 5 */,
                                  KEYS(undo) /* 7 */, KEYS(page_up)};
    const char *const shows[] = {
        in_frame(4, MODE_IS("once", 1)),
        in_frame(5, INTRO("3 animations in animations/dog.ludo")),
        in_frame(5, written("Undo", 750, 135, 16, MUTED)),
        in_frame(9, INTRO("3 animations in animations/cat.ludo")),
        in_frame(9, MODE_IS("loop", 1)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 11, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.animation, cat()) == 0);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_mode_is_switched();
    check_an_animation_is_added();
    check_an_animation_is_renamed();
    check_an_animation_is_duplicated();
    check_an_animation_is_deleted();
    check_the_frames_are_reversed();
    check_the_times_are_evened_out();
    check_a_name_is_refused_as_it_is_typed();
    check_the_rows_follow_the_changes();
    check_a_block_is_selected();
    check_an_empty_file_gets_its_first_animation();
    check_an_edit_from_outside_drops_a_name();
    check_an_edit_just_before_a_change_wins();
    check_a_change_of_a_file_that_is_gone();
    check_a_write_that_fails_is_told();
    check_a_file_that_cannot_be_read_is_not_changed();
    check_a_change_is_saved_before_another_file_opens();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
