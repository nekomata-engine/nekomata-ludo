/* The Animation tab's files: which there are, which is open, what is wrong with one, and what
   becomes of it when another program changes it. */
#include "test.h"
#include "tools_play.h"

static const ludo_key page_up[] = {LUDO_KEY_PAGE_UP};
static const ludo_key page_down[] = {LUDO_KEY_PAGE_DOWN};

#define SPRITES PNG("sprites.png", FOUR_SPRITES)

/* A file with one animation of one frame. */
#define ONE(name)                                                                                  \
    "use \"anim\"\n"                                                                               \
    "pub const ANIMATIONS: [1]anim.Animation = { { name = \"" name                                 \
    "\", first = 0, count = 1 } }\n"                                                               \
    "pub const FRAMES: [1]anim.AnimationFrame = { { sprite = 3, ms = 1000 } }\n"

#define INTRO(words) written(words, 30, 99, 16, DIM)
/* In the list, from 0. */
#define OPEN_IS(name, i) written(name, 40, 134 + 24 * (float)(i), 16, TEXT)
#define LISTED(name, i) written(name, 40, 134 + 24 * (float)(i), 16, DIM)
#define UNDO_IS(colour) written("Undo", 750, 135, 16, colour)
/* A line of the text, from 0. */
#define LINE_IS(words, i) written(words, 711, 475 + 10 * (float)(i), 8, DIM)

/* ---- The list ---------------------------------------------------------------------------- */

/* Only the files right in the folder. The first opens by itself, a click opens another, and Page
   Up and Page Down go round. Each starts from the beginning. */
static void check_a_file_is_opened(void) {
    const file_change folder[] = {CAT,
                                  THE_ANIM_LIBRARY,
                                  SPRITES,
                                  {.path = "animations/bird.ludo", .text = ONE("fly")},
                                  {.path = "animations/old/cow.ludo", .text = ONE("moo")},
                                  {.path = "animations/notes.txt", .text = "none"},
                                  {.path = "animations/dog.ludo", .text = ONE("run")}};
    static const held script[] = {OPEN_ANIMATION,
                                  WAIT(8),
                                  CLICK(100, 160) /* let go in 12 */,
                                  KEYS(page_down) /* in 13 */,
                                  KEYS(page_down) /* in 15 */,
                                  KEYS(page_up) /* in 17 */,
                                  KEYS(page_up)};
    const char *const shows[] = {
        in_frame(2, OPEN_IS("bird", 0)),
        in_frame(2, LISTED("cat", 1)),
        in_frame(2, LISTED("dog", 2)),
        in_frame(2, INTRO("1 animation in animations/bird.ludo")),
        in_frame(2, written("fly", 235, 189, 8, TEXT)),
        in_frame(12, OPEN_IS("cat", 1)),
        in_frame(12, LISTED("bird", 0)),
        in_frame(12, INTRO("3 animations in animations/cat.ludo")),
        in_frame(12, written("16 / 1350 ms", 988, 203, 8, DIM)),
        in_frame(12, LINE_IS("pub const IDLE: usize = 0", 2)),
        in_frame(13, OPEN_IS("dog", 2)),
        in_frame(15, OPEN_IS("bird", 0)),
        in_frame(17, OPEN_IS("dog", 2)),
        in_frame(19, OPEN_IS("cat", 1)),
    };
    const play how =
        tab_play(script, COUNT(script), 20, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, "text='old"));
    LUDO_CHECK(never_does("tools.ludo", how, "text='notes"));
    LUDO_CHECK(left_behind.writes == 0);
}

/* A click on the open file, and a page with no other file, go nowhere: what was done can still be
   undone. */
static void check_the_open_file_is_not_opened_again(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION,        CLICK(263, 315) /* the mode of walk, 4 */,
                                  CLICK(100, 138),       KEYS(page_down) /* 7 */,
                                  KEYS(page_up) /* 9 */, KEYS(undo) /* 11 */};
    const char *const shows[] = {
        in_frame(4, written("once", 247, 311, 8, TEXT)),
        in_frame(6, UNDO_IS(TEXT)),
        in_frame(8, UNDO_IS(TEXT)),
        in_frame(10, UNDO_IS(TEXT)),
        in_frame(11, written("loop", 247, 311, 8, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 12, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 2);
}

/* A name that has no room in large letters is in small ones, in the list and in every other place.
 */
static void check_long_names(void) {
    static const file_change folder[] = {
        THE_ANIM_LIBRARY,
        {.path = "animations/the_hero_of_the_second_act.ludo", .text = ONE("climbs_a_ladder")},
        {.path = "animations/the_hero_of_the_second_act_who_wears_a_coat.ludo", .text = "?"}};
    static const held script[] = {OPEN_ANIMATION, KEYS(page_down)};
    const char *const shows[] = {
        in_frame(2, written("the_hero_of_the_second", 40, 138, 8, TEXT)),
        in_frame(2, written("climbs_a_ladder", 243, 248, 8, TEXT)),
        in_frame(3,
                 written("animations/the_hero_of_the_second_act_who_wears_a_coat.ludo is read-only",
                         30, 103, 8, DANGER)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 4, folder, COUNT(folder), shows, COUNT(shows)));
}

/* Eighteen are shown. The wheel goes to the others, and so does Page Up from the first. Of more
   than 64 the rest is counted. */
static void check_a_long_list(void) {
    enum { FILES = 70 };
    static char paths[FILES][32];
    static file_change folder[FILES + 1] = {THE_ANIM_LIBRARY};
    for (size_t i = 0; i < FILES; i++) {
        (void)snprintf(paths[i], sizeof paths[i], "animations/f%02u.ludo", (unsigned)i);
        folder[i + 1] = (file_change){.path = paths[i], .text = ONE("a")};
    }
    static const held script[] = {OPEN_ANIMATION, WHEEL(100, 300, -2) /* in 3 */, KEYS(page_up),
                                  WHEEL(100, 300, 1000) /* in 6 */, CLICK(100, 550)};
    const char *const shows[] = {
        in_frame(2, OPEN_IS("f00", 0)),
        in_frame(2, LISTED("f17", 17)),
        in_frame(2, written("6 more not shown", 30, 566, 8, DANGER)),
        in_frame(3, LISTED("f02", 0)),
        in_frame(4, LISTED("f46", 0)),
        in_frame(4, OPEN_IS("f63", 17)),
        in_frame(6, LISTED("f00", 0)),
        in_frame(8, OPEN_IS("f17", 17)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 9, folder, FILES + 1, shows, COUNT(shows)));
}

/* ---- The text ---------------------------------------------------------------------------- */

static void check_the_text_is_scrolled(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, WHEEL(900, 500, -1) /* in 3 */,
                                  WHEEL(900, 500, 1), WHEEL(900, 500, -100), WHEEL(900, 300, 1)};
    const char *const shows[] = {
        in_frame(2, LINE_IS("use \"anim\"", 0)),
        in_frame(3, LINE_IS("pub const WALK: usize = 1", 0)),
        in_frame(4, LINE_IS("use \"anim\"", 0)),
        in_frame(5, LINE_IS("}", 18)),
        in_frame(6, LINE_IS("}", 18)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 7, folder, COUNT(folder), shows, COUNT(shows)));
}

/* ---- What is wrong ----------------------------------------------------------------------- */

/* Clicks and keys all over it leave the file as it is. Its text can still be read. */
static void check_what_is_not_understood_is_read_only(void) {
    const file_change folder[] = {
        {.path = "animations/cat.ludo", .text = cat_with("usize = 1", "usize = 2")},
        THE_ANIM_LIBRARY,
        SPRITES};
    static const ludo_key some_keys[] = {LUDO_KEY_P, LUDO_KEY_HOME, LUDO_KEY_DOWN};
    static const held script[] = {OPEN_ANIMATION,   CLICK(300, 260), CLICK(500, 260),
                                  CLICK(1040, 145), KEYS(some_keys), CLICK(300, 550),
                                  KEYS(undo),       WAIT(70)};
    const char *const shows[] = {
        in_frame(2, written("animations/cat.ludo is read-only", 30, 99, 16, DANGER)),
        in_frame(2,
                 written("line 4: this is the number of another animation", 235, 144, 8, DANGER)),
        in_frame(2, LINE_IS("pub const WALK: usize = 2", 3)),
        in_frame(80, written("animations/cat.ludo is read-only", 30, 99, 16, DANGER)),
    };
    const play how =
        tab_play(script, COUNT(script), 80, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(never_does("tools.ludo", how, "text='Pause'"));
    LUDO_CHECK(left_behind.writes == 0);
}

static void check_what_is_missing_is_said(void) {
    static const held script[] = {OPEN_ANIMATION};
    const char *const empty[] = {
        written("This folder has no animation files", 30, 99, 16, DIM),
        written("Each is a file such as animations/hero.ludo. New file makes one.", 30, 119, 8,
                DIM),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 2, NULL, 0, empty, COUNT(empty)));
    const file_change folder[] = {CAT};
    const char *const shows[] = {
        written("Animation files will not compile: this game has no libs/anim.", 30, 119, 8,
                DANGER),
        written("no sprites.png", 245, 480, 16, MUTED),
        written("idle", 235, 189, 8, TEXT),
        /* The blocks have their numbers all the same. */
        written("1 1200ms", 453, 262, 8, TEXT),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 3, folder, COUNT(folder), shows, COUNT(shows)));
    const file_change damaged[] = {CAT, THE_ANIM_LIBRARY, PNG("sprites.png", "damaged")};
    const char *const bad[] = {written("sprites.png cannot be read", 245, 480, 16, DANGER)};
    const play how = tab_play(script, COUNT(script), 3, damaged, COUNT(damaged), bad, COUNT(bad));
    LUDO_CHECK(never_does("tools.ludo", how, "Animation files will not compile"));
    /* A file with no animations in it is one that the tools could have written. */
    static const file_change nothing_in_it[] = {
        THE_ANIM_LIBRARY,
        {.path = "animations/new.ludo",
         .text = "use \"anim\"\npub const ANIMATIONS: [0]anim.Animation = {}\n"
                 "pub const FRAMES: [0]anim.AnimationFrame = {}\n"}};
    const char *const says[] = {
        written("0 animations in animations/new.ludo", 30, 99, 16, DIM),
        written("this file has no animations", 431, 253, 16, MUTED),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 3, nothing_in_it, COUNT(nothing_in_it), says,
                         COUNT(says)));
}

/* ---- Other programs ---------------------------------------------------------------------- */

/* A frame looks at the folder when it is the first of a second: 61, 121 and so on. What plays goes
   on, and the animation that was selected is so still, though it has another place. */
static void check_a_change_from_outside_shows(void) {
    const file_change folder[] = {
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 30,
         .path = "animations/cat.ludo",
         .text = "use \"anim\"\n"
                 "pub const ANIMATIONS: [2]anim.Animation = {\n"
                 "  { name = \"jump\", first = 0, count = 1 },\n"
                 "  { name = \"idle\", first = 1, count = 1 },\n}\n"
                 "pub const FRAMES: [2]anim.AnimationFrame = {\n"
                 "  { sprite = 3, ms = 100 },\n  { sprite = 4, ms = 5000 },\n}\n"},
        {.frame = 90, .path = "sprites.png", .text = PICTURE "x\n"},
        {.frame = 150, .path = "sprites.png"},
    };
    static const held script[] = {OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(60, INTRO("3 animations in animations/cat.ludo")),
        in_frame(61, INTRO("2 animations in animations/cat.ludo")),
        in_frame(61, SAID("animations/cat.ludo was changed by another")),
        in_frame(61, written("idle", 243, 288, 16, TEXT)),
        in_frame(62, written("1016 / 5000 ms", 988, 203, 8, DIM)),
        in_frame(61, LINE_IS("  { name = \"jump\", first = 0, count = 1 },", 2)),
        in_frame(181, written("no sprites.png", 245, 480, 16, MUTED)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 120, folder, COUNT(folder), shows, 6));
    LUDO_CHECK(pixel_at(263, 158) == RED && pixel_at(346, 158) == PINK);
    LUDO_CHECK(tab_plays(script, COUNT(script), 121, folder, COUNT(folder), shows, 6));
    LUDO_CHECK(pixel_at(263, 158) == BACK);
    LUDO_CHECK(tab_plays(script, COUNT(script), 181, folder, COUNT(folder), shows, COUNT(shows)));
}

/* It is half written for a moment, as some programs do. */
static void check_a_damaged_sheet_leaves_the_sprites(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.frame = 30, .path = "sprites.png", .text = "damaged"}};
    static const held script[] = {OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(61, written("sprites.png cannot be read", 245, 480, 16, DANGER))};
    LUDO_CHECK(tab_plays(script, COUNT(script), 61, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(pixel_at(263, 158) == DARK_BLUE);
}

/* The open file goes, and the one that has its place opens. Then all go, and one comes. */
static void check_a_file_that_goes(void) {
    const file_change folder[] = {
        {.path = "animations/a.ludo", .text = ONE("first")},
        {.path = "animations/b.ludo", .text = ONE("second")},
        {.path = "animations/c.ludo", .text = ONE("third")},
        THE_ANIM_LIBRARY,
        {.frame = 30, .path = "animations/b.ludo"},
        {.frame = 90, .path = "animations/c.ludo"},
        {.frame = 150, .path = "animations/a.ludo"},
        {.frame = 210, .path = "animations/z.ludo", .text = ONE("last")},
    };
    static const held script[] = {OPEN_ANIMATION, KEYS(page_down)};
    const char *const shows[] = {
        in_frame(3, OPEN_IS("b", 1)),
        in_frame(61, OPEN_IS("c", 1)),
        in_frame(61, INTRO("1 animation in animations/c.ludo")),
        in_frame(61, written("third", 235, 189, 8, TEXT)),
        in_frame(61, SAID("animations/b.ludo was deleted by another")),
        in_frame(121, OPEN_IS("a", 0)),
        in_frame(181, INTRO("This folder has no animation files")),
        in_frame(241, OPEN_IS("z", 0)),
        in_frame(241, written("last", 235, 189, 8, TEXT)),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 241, folder, COUNT(folder), shows, COUNT(shows)));
}

/* What was read stays, and plays. */
static void check_a_file_that_cannot_be_read_for_a_while(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.frame = 30, .failing = LUDO_FILE_FAILED}, {.frame = 90}};
    static const held script[] = {OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(61, written("animations/cat.ludo is read-only", 30, 99, 16, DANGER)),
        in_frame(61, written("the file could not be read", 30, 119, 8, DANGER)),
        in_frame(62, written("1016 / 1350 ms", 988, 203, 8, DIM)),
        in_frame(121, INTRO("3 animations in animations/cat.ludo")),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 121, folder, COUNT(folder), shows, COUNT(shows)));
}

/* The list comes with the folder. */
static void check_a_folder_that_cannot_be_read_at_first(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.failing = LUDO_FILE_FAILED}, {.frame = 30}};
    static const held script[] = {OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(2, written("The folder could not be read", 30, 99, 16, DANGER)),
        in_frame(30, INTRO("3 animations in animations/cat.ludo")),
    };
    LUDO_CHECK(tab_plays(script, COUNT(script), 30, folder, COUNT(folder), shows, COUNT(shows)));
}

/* The Palette tab is not disturbed by what happens to the animations. */
static void check_the_tab_rests_while_it_is_not_shown(void) {
    const file_change folder[] = {
        ROOFTOPS,
        THE_LIBRARY,
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 30, .path = "animations/cat.ludo", .text = cat_with("ms = 1200", "ms = 1300")}};
    static const held script[] = {OPEN_ANIMATION, CLICK(60, 40), WAIT(120), OPEN_ANIMATION};
    const char *const shows[] = {
        in_frame(4, written("10 colours in palette.ludo", 30, 99, 16, DIM)),
        in_frame(128, written("83 / 1350 ms", 988, 203, 8, DIM)),
        in_frame(181, SAID("animations/cat.ludo was changed by another")),
    };
    const play how =
        tab_play(script, COUNT(script), 181, folder, COUNT(folder), shows, COUNT(shows));
    LUDO_CHECK(
        never_does("tools.ludo", how, in_frame(121, "fill_text\ttarget=3\ttext='animations/")));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_file_is_opened();
    check_the_open_file_is_not_opened_again();
    check_long_names();
    check_a_long_list();
    check_the_text_is_scrolled();
    check_what_is_not_understood_is_read_only();
    check_what_is_missing_is_said();
    check_a_change_from_outside_shows();
    check_a_damaged_sheet_leaves_the_sprites();
    check_a_file_that_goes();
    check_a_file_that_cannot_be_read_for_a_while();
    check_a_folder_that_cannot_be_read_at_first();
    check_the_tab_rests_while_it_is_not_shown();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
