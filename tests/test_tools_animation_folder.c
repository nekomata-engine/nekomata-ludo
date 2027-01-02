/* Animation files are made, renamed and deleted in the Animation tab. ludo checks each file that is
   written here (tools_play.h). */
#include "test.h"
#include "tools_play.h"

#include <string.h>

#define SPRITES PNG("sprites.png", FOUR_SPRITES)
#define CAT_BY(name) {.path = "animations/" name ".ludo", .text = cat()}

static const ludo_key escape[] = {LUDO_KEY_ESCAPE};
static const ludo_key page_down[] = {LUDO_KEY_PAGE_DOWN};
static const ludo_key backspace[] = {LUDO_KEY_BACKSPACE};

/* The buttons below the list. The field of a name is over the second. */
#define NEW_FILE 125, 590
#define RENAME 125, 621
#define DELETE 125, 652
#define MODE(i) 263, 271 + 44 * (i)

#define FIELD outlined(30, 606, 350, 30, 1, ACCENT)
#define FIELD_HAS(name) written(name, 38, 613, 16, 0x1e1e1e) /* and all of it is selected */
#define HINT written("Enter: rename  Esc: cancel", 388, 617, 8, DIM)
#define REFUSED(words) written(words, 388, 617, 8, DANGER)
#define DELETE_IS(words, x, colour) written(words, x, 644, 16, colour)
#define ASKS DELETE_IS("Delete?", 69, DANGER)
#define RESTS DELETE_IS("Delete", 77, DANGER)

#define INTRO(words) written(words, 30, 99, 16, DIM)
#define OPEN_IS(name, i) written(name, 40, 134 + 24 * (float)(i), 16, TEXT)
#define LISTED(name, i) written(name, 40, 134 + 24 * (float)(i), 16, DIM)
#define NOT_SAVED written("not saved", 890, 99, 16, DANGER)
#define UNDO_IS(colour) written("Undo", 750, 135, 16, colour)

#define AT_PATH(name) "\tpath='animations/" name ".ludo'"
#define DELETES(name) "delete_file\tfolder=1" AT_PATH(name)
#define RENAMES(name, to) "rename_file\tfolder=1" AT_PATH(name) "\tto='animations/" to ".ludo'"
#define WRITES(name) "write_file\tfolder=1" AT_PATH(name)

#define PLAYS(script, frames, folder, shows)                                                       \
    LUDO_CHECK(tab_plays(script, COUNT(script), frames, folder, COUNT(folder), shows, COUNT(shows)))
#define NEVER(script, frames, folder, shows, part)                                                 \
    LUDO_CHECK(never_does(                                                                         \
        "tools.ludo",                                                                              \
        tab_play(script, COUNT(script), frames, folder, COUNT(folder), shows, COUNT(shows)),       \
        part))

/* What a new file has: tests/anim.ludo plays one. */
#define NEW_TEXT                                                                                   \
    "use \"anim\"\n\npub const IDLE: usize = 0\n\n"                                                \
    "pub const ANIMATIONS: [1]anim.Animation = {\n  { name = \"idle\", first = 0, count = 0 "      \
    "},\n}\n\npub const FRAMES: [0]anim.AnimationFrame = {}\n"

/* ---- A new one --------------------------------------------------------------------------- */

/* It opens, and so does its name. Escape and Enter both keep the name, and the next one is counted
   on. */
static void check_a_file_is_made(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, NEW_FILE) /* 4 */, KEYS(escape) /* 5 */,
                                  ON(CLICK, NEW_FILE) /* 8 */, KEYS(enter) /* 9 */};
    const char *const shows[] = {
        in_frame(2, written("New file", 61, 582, 16, TEXT)),
        in_frame(4, WRITES("anim_1")),
        in_frame(4, INTRO("1 animation in animations/anim_1.ludo")),
        in_frame(4, OPEN_IS("anim_1", 0)),
        in_frame(4, LISTED("cat", 1)),
        in_frame(4, written("idle", 243, 244, 16, TEXT)),
        in_frame(4, FIELD),
        in_frame(4, FIELD_HAS("anim_1")),
        in_frame(4, HINT),
        in_frame(4, SAID("animations/anim_1.ludo is new.")),
        in_frame(8, OPEN_IS("anim_2", 1)),
        in_frame(8, FIELD_HAS("anim_2")),
        in_frame(10, INTRO("1 animation in animations/anim_2.ludo")),
    };
    PLAYS(script, 11, folder, shows);
    LUDO_CHECK(left_behind.writes == 2);
    LUDO_CHECK(strcmp(left_behind.animation, NEW_TEXT) == 0);
    NEVER(script, 11, folder, shows, in_frame(5, FIELD));
    NEVER(script, 11, folder, shows, in_frame(9, FIELD));
    NEVER(script, 11, folder, shows, "rename_file");
}

/* The folder may have none, and a number is taken in whatever case. */
static void check_the_next_free_name_is_taken(void) {
    static const file_change none[] = {THE_ANIM_LIBRARY};
    const file_change some[] = {CAT_BY("ANIM_1"), CAT_BY("anim_2"), CAT_BY("anim_4"),
                                THE_ANIM_LIBRARY};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, NEW_FILE)};
    const char *const first[] = {in_frame(4, INTRO("1 animation in animations/anim_1.ludo"))};
    const char *const third[] = {in_frame(4, INTRO("1 animation in animations/anim_3.ludo"))};
    PLAYS(script, 5, none, first);
    PLAYS(script, 5, some, third);
}

static void check_a_change_is_saved_before_a_new_file(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.failing_writes = LUDO_FILE_FAILED}, {.frame = 7}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)) /* 4 */, WAIT(4),
                                  ON(CLICK, MODE(0)) /* 10 */, ON(CLICK, NEW_FILE)};
    const char *const shows[] = {in_frame(10, WRITES("cat")), in_frame(12, WRITES("anim_1")),
                                 in_frame(12, UNDO_IS(MUTED))};
    PLAYS(script, 13, folder, shows);
}

/* A change that the disk refused is written again before another file opens. */
static void check_a_refused_change_is_saved_before_another_file(void) {
    const file_change folder[] = {
        CAT,         THE_ANIM_LIBRARY, SPRITES, CAT_BY("dog"), {.failing_writes = LUDO_FILE_FAILED},
        {.frame = 7}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)) /* 4 */, WAIT(4),
                                  KEYS(page_down) /* 9 */};
    static const held makes[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)) /* 4 */, WAIT(4),
                                 ON(CLICK, NEW_FILE) /* 10 */};
    const char *const shows[] = {
        in_frame(5, NOT_SAVED),
        in_frame(9, WRITES("cat")),
        in_frame(9, OPEN_IS("dog", 1)),
    };
    PLAYS(script, 11, folder, shows);
    LUDO_CHECK(strcmp(left_behind.animation,
                      cat_with("\"walk\", first", "\"walk\", mode = anim.Mode.once, first")) == 0);
    LUDO_CHECK(left_behind.writes == 2);
    NEVER(script, 11, folder, shows, in_frame(10, NOT_SAVED));
    const char *const first[] = {in_frame(10, WRITES("cat")), in_frame(10, WRITES("anim_1"))};
    PLAYS(makes, 11, folder, first);
    LUDO_CHECK(left_behind.writes == 3);
}

/* Where it is refused again, the file stays open with the change and its undo. Going to the
   Palette tab and back drops nothing either. */
static void check_a_refused_change_keeps_its_file_open(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, CAT_BY("dog"), {.failing_writes = LUDO_FILE_FAILED}};
    static const held script[] = {OPEN_ANIMATION,
                                  ON(CLICK, MODE(1)) /* 4 */,
                                  KEYS(page_down) /* 5 */,
                                  CLICK(100, 160) /* 8 */,
                                  ON(CLICK, NEW_FILE) /* 10 */,
                                  CLICK(100, 40) /* 12: the palette */,
                                  OPEN_ANIMATION /* 14 */,
                                  WAIT(1)};
#define STAYS(frame)                                                                               \
    in_frame(frame, OPEN_IS("cat", 0)), in_frame(frame, NOT_SAVED),                                \
        in_frame(frame, UNDO_IS(TEXT)), in_frame(frame, written("once", 247, 311, 8, TEXT))
#define TOLD(frame)                                                                                \
    in_frame(frame, SAID("animations/cat.ludo could not be saved, so it")),                        \
        in_frame(frame, SAID_BELOW("stays open."))
    const char *const shows[] = {STAYS(5),  TOLD(5),  STAYS(8), TOLD(8),
                                 STAYS(10), TOLD(10), STAYS(15)};
    PLAYS(script, 16, folder, shows);
    LUDO_CHECK(left_behind.writes == 4);
    NEVER(script, 16, folder, shows, WRITES("anim_1"));
}

static void check_a_file_that_cannot_be_made(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.failing_writes = LUDO_FILE_FAILED}};
    static const held script[] = {OPEN_ANIMATION, CLICK(300, 292), ON(CLICK, NEW_FILE), WAIT(1)};
    const char *const shows[] = {
        in_frame(6, SAID("animations/anim_1.ludo could not be made.")),
        in_frame(6, INTRO("3 animations in animations/cat.ludo")),
        in_frame(6, written("walk", 243, 288, 16, TEXT)),
    };
    PLAYS(script, 7, folder, shows);
    NEVER(script, 7, folder, shows, in_frame(7, FIELD));
}

/* More than the list has room for would be files that nobody sees. */
static void check_the_list_is_full(void) {
    enum { FILES = 64 };
    static char paths[FILES][32];
    static file_change folder[FILES + 1] = {THE_ANIM_LIBRARY};
    for (size_t i = 0; i < FILES; i++) {
        (void)snprintf(paths[i], sizeof paths[i], "animations/f%02u.ludo", (unsigned)i);
        folder[i + 1] = (file_change){.path = paths[i], .text = NEW_TEXT};
    }
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, NEW_FILE)};
    const char *const shows[] = {in_frame(4, SAID("The tools have room for 64 animation files."))};
    PLAYS(script, 5, folder, shows);
    LUDO_CHECK(left_behind.writes == 0);
}

/* ---- Another name ------------------------------------------------------------------------ */

/* What is undone afterwards is written to the file with the new name. */
static void check_a_rename_keeps_the_history(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES, CAT_BY("dog")};
    static const held script[] = {OPEN_ANIMATION,
                                  ON(CLICK, MODE(1)) /* 4 */,
                                  ON(CLICK, RENAME) /* 6 */,
                                  TYPE("hero") /* 7 */,
                                  KEYS(enter) /* 8 */,
                                  KEYS(undo) /* 10 */,
                                  WAIT(60)};
    const char *const shows[] = {
        in_frame(2, written("Rename", 77, 613, 16, TEXT)),
        in_frame(6, FIELD_HAS("cat")),
        in_frame(8, RENAMES("cat", "hero")),
        in_frame(8, INTRO("3 animations in animations/hero.ludo")),
        in_frame(8, LISTED("dog", 0)),
        in_frame(8, OPEN_IS("hero", 1)),
        in_frame(8, written("once", 247, 311, 8, TEXT)),
        in_frame(8, UNDO_IS(TEXT)),
        in_frame(8, SAID("animations/cat.ludo is now hero.ludo. Your code")),
        in_frame(8, SAID_BELOW("still has the old name.")),
        in_frame(10, WRITES("hero")),
        in_frame(10, written("loop", 247, 311, 8, TEXT)),
    };
    PLAYS(script, 72, folder, shows);
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.animation, cat()) == 0);
    NEVER(script, 72, folder, shows, "by another");
    NEVER(script, 72, folder, shows, in_frame(8, FIELD));
}

/* A name that another file has in any case is refused, as two systems of three cannot have both. */
static void check_a_name_that_cannot_be(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES, CAT_BY("Dog")};
    static const held script[] = {OPEN_ANIMATION,
                                  KEYS(page_down) /* 3: cat */,
                                  ON(CLICK, RENAME) /* 6 */,
                                  TYPE("dog") /* 7 */,
                                  KEYS(enter) /* 8 */,
                                  KEYS(backspace) /* 10 */,
                                  TYPE("-") /* 12 */,
                                  KEYS(enter) /* 13 */};
    const char *const shows[] = {
        in_frame(7, REFUSED("another file has this name")),
        in_frame(8, REFUSED("another file has this name")),
        in_frame(10, REFUSED("this name is a word of ludo's own")),
        in_frame(12, REFUSED("a name has only letters a to z, digits and _")),
        in_frame(13, REFUSED("this name is a word of ludo's own")),
    };
    PLAYS(script, 14, folder, shows);
    NEVER(script, 14, folder, shows, "rename_file");
    static const held more[] = {
        OPEN_ANIMATION,       ON(CLICK, RENAME),        TYPE("1") /* 5 */,
        TYPE("anim") /* 6 */, KEYS(backspace) /* 7 */,  KEYS(backspace),
        KEYS(backspace),      KEYS(backspace) /* 13 */, KEYS(enter) /* 15 */};
    const char *const said[] = {
        in_frame(5, REFUSED("a name begins with a letter or _")),
        in_frame(6, REFUSED("the library anim has this name")),
        in_frame(13, written("file name", 42, 613, 16, MUTED)),
        in_frame(15, REFUSED("a name has a letter at least")),
    };
    PLAYS(more, 16, folder, said);
    NEVER(more, 16, folder, said, "rename_file");
}

/* As it is now, or with other cases, or one that ludo could not use. */
static void check_a_name_of_its_own(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held same[] = {OPEN_ANIMATION, ON(CLICK, RENAME), KEYS(enter)};
    static const held other_case[] = {OPEN_ANIMATION, ON(CLICK, RENAME), TYPE("Cat"), KEYS(enter)};
    const char *const shows[] = {in_frame(4, FIELD)};
    NEVER(same, 7, folder, shows, "rename_file");
    NEVER(same, 7, folder, shows, in_frame(5, FIELD));
    const char *const renames[] = {in_frame(6, RENAMES("cat", "Cat")),
                                   in_frame(6, OPEN_IS("Cat", 0))};
    PLAYS(other_case, 7, folder, renames);
    const file_change odd[] = {
        THE_ANIM_LIBRARY,
        {.path = "animations/"
                 "a-name-that-is-longer-than-the-field-of-a-text-can-have-letters-and-more.ludo",
         .text = NEW_TEXT}};
    const char *const empty[] = {in_frame(4, written("file name", 42, 613, 16, MUTED)),
                                 in_frame(6, INTRO("1 animation in animations/Cat.ludo"))};
    PLAYS(other_case, 7, odd, empty);
}

/* A file came in between, and nobody has looked yet. */
static void check_a_name_that_was_taken_just_now(void) {
    const file_change folder[] = {CAT,
                                  THE_ANIM_LIBRARY,
                                  SPRITES,
                                  {.frame = 5, .path = "animations/hero.ludo", .text = NEW_TEXT}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, RENAME), TYPE("hero"), KEYS(enter)};
    const char *const shows[] = {in_frame(6, REFUSED("another file has this name")),
                                 in_frame(6, FIELD)};
    PLAYS(script, 7, folder, shows);
    NEVER(script, 7, folder, shows, "rename_file");
}

/* The name can be tried again. */
static void check_a_rename_that_fails(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.failing_renames = LUDO_FILE_FAILED}, {.frame = 8}};
    static const held script[] = {
        OPEN_ANIMATION,       ON(CLICK, MODE(1)),         ON(CLICK, RENAME) /* 6 */,
        TYPE("hero") /* 7 */, KEYS(enter) /* 8, tries */, KEYS(enter) /* 10 */};
    const file_change for_long[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, {.failing_renames = LUDO_FILE_FAILED}};
    const char *const fails[] = {
        in_frame(8, SAID("animations/cat.ludo could not be renamed.")),
        in_frame(8, INTRO("3 animations in animations/cat.ludo")),
        in_frame(8, FIELD),
        in_frame(8, UNDO_IS(TEXT)),
        in_frame(8, written("once", 247, 311, 8, TEXT)),
    };
    PLAYS(script, 9, for_long, fails);
    LUDO_CHECK(left_behind.writes == 1);
    const char *const then[] = {in_frame(8, INTRO("3 animations in animations/hero.ludo"))};
    PLAYS(script, 9, folder, then);
}

/* It was not seen yet. What is on the disk shows, and keeps its name. */
static void check_an_edit_just_before_a_rename_wins(void) {
    const file_change folder[] = {
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 5, .path = "animations/cat.ludo", .text = cat_with("ms = 1200", "ms = 1300")}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, RENAME), TYPE("hero"), KEYS(enter)};
    const char *const shows[] = {
        in_frame(6, SAID("animations/cat.ludo was changed by another")),
        in_frame(6, SAID_BELOW("program and was read again. Your unfinished")),
        in_frame(6, written("1 1300ms", 453, 262, 8, TEXT)),
    };
    PLAYS(script, 7, folder, shows);
    NEVER(script, 7, folder, shows, "rename_file");
    NEVER(script, 7, folder, shows, in_frame(6, FIELD));
}

/* The longest message of them: a file's name of forty letters is a line of its own. */
static void check_long_names(void) {
#define FORTY "abcdefghijabcdefghijabcdefghijabcdefghij"
    const file_change folder[] = {THE_ANIM_LIBRARY,
                                  {.path = "animations/the_hero_of_the_second_act_who_wears_a_long_"
                                           "coat_and_a_hat.ludo",
                                   .text = NEW_TEXT}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, RENAME), TYPE(FORTY), TYPE("k"),
                                  KEYS(enter)};
    const char *const shows[] = {
        in_frame(6, REFUSED("a name has 40 letters at most")),
        in_frame(7, written("1 animation in animations/" FORTY ".ludo", 30, 103, 8, DIM)),
        in_frame(7, SAID("...t_who_wears_a_long_coat_and_a_hat.ludo is now")),
    };
    PLAYS(script, 8, folder, shows);
}

/* ---- Deleting ---------------------------------------------------------------------------- */

/* The file that has its place opens, and after the last one its neighbour before it. */
static void check_a_file_is_deleted(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES, CAT_BY("dog"), CAT_BY("bird")};
    static const held script[] = {OPEN_ANIMATION,
                                  KEYS(page_down) /* 3: cat */,
                                  ON(CLICK, MODE(1)) /* 6 */,
                                  ON(CLICK, DELETE) /* 8 */,
                                  ON(CLICK, DELETE) /* 10 */,
                                  ON(CLICK, DELETE) /* 12 */,
                                  ON(CLICK, DELETE) /* 14 */,
                                  ON(CLICK, DELETE) /* 16 */,
                                  ON(CLICK, DELETE) /* 18 */,
                                  ON(CLICK, DELETE) /* 20 */,
                                  ON(CLICK, RENAME) /* 22 */};
    const char *const shows[] = {
        in_frame(2, RESTS),
        in_frame(8, ASKS),
        in_frame(8, SAID("animations/cat.ludo is deleted if you click")),
        in_frame(8, INTRO("3 animations in animations/cat.ludo")),
        in_frame(10, DELETES("cat")),
        in_frame(10, OPEN_IS("dog", 1)),
        in_frame(10, INTRO("3 animations in animations/dog.ludo")),
        in_frame(10, UNDO_IS(MUTED)),
        in_frame(10, RESTS),
        in_frame(10, SAID("animations/cat.ludo was deleted.")),
        in_frame(14, DELETES("dog")),
        in_frame(14, OPEN_IS("bird", 0)),
        in_frame(18, DELETES("bird")),
        in_frame(18, INTRO("This folder has no animation files")),
        in_frame(18, DELETE_IS("Delete", 77, MUTED)),
        in_frame(18, written("Rename", 77, 613, 16, MUTED)),
    };
    PLAYS(script, 23, folder, shows);
    NEVER(script, 23, folder, shows, "by another");
    NEVER(script, 23, folder, shows, in_frame(8, "delete_file"));
    NEVER(script, 23, folder, shows, FIELD);
}

/* The question is there for three seconds, and for one file. */
static void check_the_question_ends(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES, CAT_BY("dog")};
    static const held waits[] = {OPEN_ANIMATION, ON(CLICK, DELETE) /* 4 */, WAIT(180),
                                 ON(CLICK, DELETE) /* 186 */};
    static const held goes[] = {OPEN_ANIMATION, ON(CLICK, DELETE), KEYS(page_down) /* 5 */,
                                ON(CLICK, DELETE) /* 8 */};
    const char *const lapses[] = {in_frame(183, ASKS), in_frame(184, RESTS), in_frame(186, ASKS)};
    NEVER(waits, 187, folder, lapses, "delete_file");
    const char *const another[] = {in_frame(4, ASKS), in_frame(5, RESTS), in_frame(8, ASKS)};
    NEVER(goes, 9, folder, another, "delete_file");
}

/* It does not wait while another tab is shown. */
static void check_the_question_ends_with_the_tab(void) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, DELETE) /* 4 */, CLICK(100, 40),
                                  OPEN_ANIMATION /* 8 */, ON(CLICK, DELETE) /* 10 */};
    const char *const shows[] = {in_frame(4, ASKS), in_frame(8, RESTS), in_frame(10, ASKS)};
    PLAYS(script, 11, folder, shows);
    NEVER(script, 11, folder, shows, "delete_file");
}

static void check_a_deletion_that_fails(void) {
    const file_change folder[] = {
        CAT, THE_ANIM_LIBRARY, SPRITES, CAT_BY("dog"), {.failing_deletes = LUDO_FILE_FAILED}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, MODE(1)), ON(CLICK, DELETE),
                                  ON(CLICK, DELETE) /* 8 */};
    const char *const shows[] = {
        in_frame(8, DELETES("cat")),
        in_frame(8, SAID("animations/cat.ludo could not be deleted.")),
        in_frame(8, INTRO("3 animations in animations/cat.ludo")),
        in_frame(8, RESTS),
        in_frame(8, UNDO_IS(TEXT)),
        in_frame(8, written("once", 247, 311, 8, TEXT)),
    };
    PLAYS(script, 9, folder, shows);
}

/* What the author has not seen is not deleted. */
static void check_an_edit_just_before_a_deletion_wins(void) {
    const file_change folder[] = {
        CAT,
        THE_ANIM_LIBRARY,
        SPRITES,
        {.frame = 5, .path = "animations/cat.ludo", .text = cat_with("ms = 1200", "ms = 1300")}};
    static const held script[] = {OPEN_ANIMATION, ON(CLICK, DELETE), ON(CLICK, DELETE)};
    const char *const shows[] = {
        in_frame(6, SAID("animations/cat.ludo was changed by another")),
        in_frame(6, RESTS),
    };
    NEVER(script, 7, folder, shows, "delete_file");
}

/* ---- Files that are not understood -------------------------------------------------------- */

/* They are not written, but they have a name and can go. */
static void check_a_read_only_file(void) {
    const file_change folder[] = {THE_ANIM_LIBRARY, {.path = "animations/odd.ludo", .text = "?"}};
    static const held script[] = {OPEN_ANIMATION,    ON(CLICK, RENAME),
                                  TYPE("even"),      KEYS(enter) /* 6 */,
                                  ON(CLICK, DELETE), ON(CLICK, DELETE) /* 11 */};
    const char *const shows[] = {
        in_frame(6, written("animations/even.ludo is read-only", 30, 99, 16, DANGER)),
        in_frame(11, DELETES("even")),
        in_frame(11, INTRO("This folder has no animation files")),
    };
    PLAYS(script, 12, folder, shows);
    LUDO_CHECK(left_behind.writes == 0);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_file_is_made();
    check_the_next_free_name_is_taken();
    check_a_change_is_saved_before_a_new_file();
    check_a_refused_change_is_saved_before_another_file();
    check_a_refused_change_keeps_its_file_open();
    check_a_file_that_cannot_be_made();
    check_the_list_is_full();
    check_a_rename_keeps_the_history();
    check_a_name_that_cannot_be();
    check_a_name_of_its_own();
    check_a_name_that_was_taken_just_now();
    check_a_rename_that_fails();
    check_an_edit_just_before_a_rename_wins();
    check_long_names();
    check_a_file_is_deleted();
    check_the_question_ends();
    check_the_question_ends_with_the_tab();
    check_a_deletion_that_fails();
    check_an_edit_just_before_a_deletion_wins();
    check_a_read_only_file();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
