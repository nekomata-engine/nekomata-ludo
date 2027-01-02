/* Changing the list of palette slots: adding, inserting, deleting, renaming and moving one. */
#include "slot_palettes.h"
#include "test.h"
#include "tools_play.h"

#include <string.h>

static const ludo_key backspace[] = {LUDO_KEY_BACKSPACE};
static const ludo_key home[] = {LUDO_KEY_HOME};
static const ludo_key alt_left[] = {LUDO_KEY_LEFT_ALT, LUDO_KEY_LEFT};
static const ludo_key alt_right[] = {LUDO_KEY_RIGHT_ALT, LUDO_KEY_RIGHT};
static const ludo_key alt_up[] = {LUDO_KEY_LEFT_ALT, LUDO_KEY_UP};
static const ludo_key alt_down[] = {LUDO_KEY_LEFT_ALT, LUDO_KEY_DOWN};
static const ludo_key right_alone[] = {LUDO_KEY_RIGHT};

/* On the swatches of a palette of up to four slots, which are beside each other. */
#define FIRST 100, 300
#define SECOND 235, 300
#define THIRD 370, 300
/* On the buttons, and on the name. */
#define ADD 940, 580
#define INSERT 1070, 580
#define DELETE 1190, 580
#define NAME 1000, 153

static const file_change three[] = {{.path = "palette.ludo", .text = THREE_SLOTS}, THE_LIBRARY};

static bool is_left(const char *palette, size_t writes) {
    const bool is = strcmp(left_behind.palette, palette) == 0 && left_behind.writes == writes;
    if (!is) {
        (void)fprintf(stderr, "after %zu write(s) the palette is:\n%s", left_behind.writes,
                      left_behind.palette);
    }
    return is;
}

/* Plays `script` over three slots, for which `palette` is then the file. Ctrl+Z after it brings the
   file back that there was, and there is no more to undo: it was one step. */
static void check_one_step(const held *script, size_t count, unsigned frames, const char *palette,
                           const char *const *shows, size_t show_count) {
    held with_undo[16];
    play how = {.frames = frames,
                .script = script,
                .script_count = count,
                .changes = three,
                .change_count = COUNT(three),
                .shows = shows,
                .show_count = show_count};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(is_left(palette, 1));
    LUDO_CHECK(is_taken_by_ludo(palette));
    LUDO_CHECK(count + 4 <= COUNT(with_undo));
    memcpy(with_undo, script, count * sizeof *script);
    memcpy(with_undo + count, (const held[]){KEYS(undo), KEYS(undo)}, 4 * sizeof *script);
    how.script = with_undo;
    how.script_count = count + 4;
    how.frames = frames + 4;
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(is_left(THREE_SLOTS, 2));
}

static void check_the_palettes_here_are_ludos(void) { LUDO_CHECK(is_taken_by_ludo(THREE_SLOTS)); }

/* ---- Adding and deleting ------------------------------------------------------------------ */

static void check_a_slot_is_added_at_the_end(void) {
    static const held script[] = {ON(CLICK, ADD)};
    const char *const shows[] = {
        in_frame(1, written("Add", 922, 570, 16, BACK)),
        in_frame(1, written("colour 1 of 3", 890, 126, 16, TEXT)),
        in_frame(2, written("colour 4 of 4", 890, 126, 16, TEXT)),
        in_frame(2, written("colour_4", 890, 150, 8, TEXT)),
        in_frame(2, written("not painted", 1080, 258, 8, DIM)),
    };
    check_one_step(script, COUNT(script), 2, ONE_ADDED, shows, COUNT(shows));
}

static void check_a_slot_is_inserted_after_the_selected(void) {
    static const held script[] = {ON(CLICK, INSERT)};
    const char *const shows[] = {in_frame(2, written("colour 2 of 4", 890, 126, 16, TEXT))};
    check_one_step(script, COUNT(script), 2, ONE_INSERTED, shows, COUNT(shows));
}

/* What a game does that has the name still, test_reload.c plays. */
static void check_a_slot_is_deleted(void) {
    static const held script[] = {ON(CLICK, SECOND), ON(CLICK, DELETE)};
    const char *const shows[] = {
        in_frame(4, written("colour 2 of 2", 890, 126, 16, TEXT)),
        in_frame(4, written("moon", 890, 150, 8, TEXT)),
        in_frame(4, written("If the game still uses sun, its compile errors", 850, 654, 8, TEXT)),
        in_frame(4, written("in the terminal name the places.", 850, 666, 8, TEXT)),
    };
    check_one_step(script, COUNT(script), 4, SUN_DELETED, shows, COUNT(shows));
}

/* The button that cannot be used is dim, and says why. */
static void check_one_slot_stays(void) {
    static const file_change folder[] = {{.path = "palette.ludo", .text = SUN_DELETED},
                                         THE_LIBRARY};
    static const held script[] = {ON(CLICK, DELETE), WAIT(1), ON(CLICK, DELETE)};
    const char *const shows[] = {
        in_frame(1, written("colour 1 of 2", 890, 126, 16, TEXT)),
        in_frame(3, written("colour 1 of 1", 890, 126, 16, TEXT)),
        in_frame(3, written("Delete", 1144, 570, 16, MUTED)),
        in_frame(5, written("A palette has one colour at least.", 850, 654, 8, TEXT)),
        in_frame(6, written("colour 1 of 1", 890, 126, 16, TEXT)),
    };
    const play how = {.frames = 6,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* 255 slots, whose names are c0, c1 and so on. */
static const char *nearly_full(void) {
    static char text[32768];
    size_t at = (size_t)snprintf(
        text, sizeof text, "use \"nekomata\"\npub const SLOTS: [255]nekomata.PaletteSlot = {\n");
    for (unsigned i = 0; i < 255; i++) {
        at += (size_t)snprintf(text + at, sizeof text - at, "{ name = \"c%u\", colour = %u },\n", i,
                               i);
    }
    (void)snprintf(text + at, sizeof text - at, "}\n");
    return text;
}

static void check_there_are_256_slots_at_most(void) {
    const file_change folder[] = {{.path = "palette.ludo", .text = nearly_full()}, THE_LIBRARY};
    static const held script[] = {ON(CLICK, ADD), ON(CLICK, ADD), WAIT(1), ON(CLICK, INSERT)};
    const char *const shows[] = {
        in_frame(2, written("colour 256 of 256", 890, 126, 16, TEXT)),
        in_frame(3, written("Add", 922, 570, 16, MUTED)),
        in_frame(3, written("Insert", 1021, 570, 16, MUTED)),
        in_frame(4, written("A palette has 256 colours at most.", 850, 654, 8, TEXT)),
        in_frame(7, written("colour 256 of 256", 890, 126, 16, TEXT)),
    };
    const play how = {.frames = 7,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* ---- Renaming ----------------------------------------------------------------------------- */

/* A letter that is refused in between does not matter. */
static void check_a_slot_is_renamed(void) {
    static const held script[] = {ON(CLICK, SECOND), ON(CLICK, NAME), TYPE("glow"), TYPE("-"),
                                  KEYS(enter)};
    const char *const shows[] = {
        in_frame(2, outlined(884, 145, 366, 18, 1, 0x444444)),
        in_frame(3, outlined(884, 145, 366, 18, 1, ACCENT)),
        in_frame(3, written("sun", 890, 150, 8, BACK)), /* selected, so that typing replaces it */
        in_frame(5, written("glow", 890, 150, 8, TEXT)),
        in_frame(5, written("sun", 175, 644, 8, DIM)),
        in_frame(7, written("glow", 175, 644, 8, DIM)),
        in_frame(7, written("If the game still uses sun, its compile errors", 850, 654, 8, TEXT)),
        in_frame(7, written("in the terminal name the places.", 850, 666, 8, TEXT)),
    };
    check_one_step(script, COUNT(script), 8, SUN_RENAMED, shows, COUNT(shows));
}

/* What no letter can mend is not taken. What one can, stays with its reason, which goes when it is
   mended, and Enter does not take it before. */
static void check_a_name_is_refused_as_it_is_typed(void) {
    static const held script[] = {
        ON(CLICK, SECOND), ON(CLICK, NAME),                                   /* to frame 4 */
        TYPE("1"),         TYPE("-"),       TYPE("sky"),     KEYS(enter),     /* 5, 6, 7, 8 and 9 */
        TYPE("-"),         TYPE("2"),       KEYS(backspace), KEYS(backspace), /* 10, 11, 12, 14 */
        KEYS(home),        KEYS(backspace), TYPE("_"),                        /* 16, 18, 20 */
    };
    const char *const shows[] = {
        in_frame(5, written("sun", 890, 150, 8, BACK)),
        in_frame(5, written("a name begins with a letter or _", 890, 272, 8, DANGER)),
        in_frame(6, written("sun", 890, 150, 8, BACK)),
        in_frame(6, written("a name has only letters a to z, digits and _", 890, 272, 8, DANGER)),
        in_frame(7, written("sky", 890, 150, 8, TEXT)),
        in_frame(7, written("another colour has this name", 890, 272, 8, DANGER)),
        in_frame(9, written("another colour has this name", 890, 272, 8, DANGER)),
        in_frame(10, written("sky", 890, 150, 8, TEXT)),
        in_frame(10, written("a name has only letters a to z, digits and _", 890, 272, 8, DANGER)),
        in_frame(11, written("sky2", 890, 150, 8, TEXT)),
        in_frame(11, written("", 890, 272, 8, DANGER)),
        in_frame(12, written("another colour has this name", 890, 272, 8, DANGER)),
        in_frame(14, written("", 890, 272, 8, DANGER)),
        in_frame(20, written("_sk", 890, 150, 8, TEXT)),
    };
    const play how = {.frames = 22,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = three,
                      .change_count = COUNT(three),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(is_left(THREE_SLOTS, 0));
}

/* Each is the whole name, with the reason that stays after Enter. */
static void check_a_name_that_will_not_do_is_not_entered(void) {
    static const struct {
        const char *name;
        const char *why;
    } bad[] = {
        {"end", "this name is a word of ludo's own"},
        {"_", "_ alone is no name"},
        {"SLOTS", "palette.ludo itself uses this name"},
        {"nekomata", "palette.ludo itself uses this name"},
        {"moon", "another colour has this name"},
        {"a_name_that_has_one_letter_more_than_forty", "a name has 40 letters at most"},
    };
    for (size_t i = 0; i < COUNT(bad); i++) {
        const held script[] = {ON(CLICK, SECOND), ON(CLICK, NAME), TYPE(bad[i].name)};
        const held entered[] = {ON(CLICK, SECOND), ON(CLICK, NAME), TYPE(bad[i].name), KEYS(enter)};
        const char *const shows[] = {in_frame(5, written(bad[i].why, 890, 272, 8, DANGER)),
                                     in_frame(7, written(bad[i].why, 890, 272, 8, DANGER))};
        play how = {.frames = 5,
                    .script = script,
                    .script_count = COUNT(script),
                    .changes = three,
                    .change_count = COUNT(three),
                    .shows = shows,
                    .show_count = 1};
        LUDO_CHECK(plays(&how));
        if (strlen(bad[i].name) <= 40) {
            how.script = entered;
            how.script_count = COUNT(entered);
            how.frames = 7;
            how.show_count = 2;
            LUDO_CHECK(plays(&how));
            LUDO_CHECK(is_left(THREE_SLOTS, 0));
        }
    }
}

/* Undoing takes a name away as well: the new one of a rename, and that of an added slot. Undoing a
   deletion or a move takes none. */
static void check_undo_says_which_name_is_gone(void) {
    static const struct {
        held hands[8];
        unsigned undone; /* in this frame, the one after these hands */
        const char *says;
    } tries[] = {
        {{ON(CLICK, SECOND), ON(CLICK, NAME), TYPE("glow"), KEYS(enter)},
         8,
         "If the game still uses glow, its compile errors"},
        {{ON(CLICK, INSERT), WAIT(1)}, 4, "If the game still uses colour_2, its compile"},
        {{ON(CLICK, ADD), WAIT(1)}, 4, "If the game still uses colour_4, its compile"},
        {{ON(CLICK, DELETE), WAIT(250)}, 253, NULL},
        {{KEYS(alt_right)}, 3, NULL},
    };
    for (size_t i = 0; i < COUNT(tries); i++) {
        held script[COUNT(tries[i].hands) + 2];
        size_t hands = 0;
        while (tries[i].hands[hands].frames > 0) {
            script[hands] = tries[i].hands[hands];
            hands++;
        }
        memcpy(script + hands, (const held[]){KEYS(undo)}, 2 * sizeof *script);
        const bool speaks = tries[i].says != NULL;
        const char *const shows[] = {in_frame(tries[i].undone, SAID(speaks ? tries[i].says : ""))};
        const play how = tab_play(script, hands + 2, tries[i].undone + 1, three, COUNT(three),
                                  shows, speaks ? 1 : 0);
        LUDO_CHECK(
            speaks ? plays(&how)
                   : never_does("tools.ludo", how,
                                in_frame(tries[i].undone, "fill_rect\ttarget=3\tposition.x=840 ")));
        LUDO_CHECK(is_left(THREE_SLOTS, 2));
    }
}

/* No change, no write, and nothing to look for in the game. */
static void check_the_same_name_is_no_change(void) {
    static const held script[] = {ON(CLICK, SECOND), ON(CLICK, NAME), TYPE("sun"), KEYS(enter)};
    const char *const shows[] = {in_frame(7, outlined(884, 145, 366, 18, 1, 0x444444))};
    const play how = {.frames = 8,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = three,
                      .change_count = COUNT(three),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("tools.ludo", how, "If the game still uses"));
    LUDO_CHECK(is_left(THREE_SLOTS, 0));
}

/* ---- Moving ------------------------------------------------------------------------------- */

/* The swatch under the pointer shows where the slot would land. */
static void check_a_slot_is_dragged(void) {
    static const held script[] = {ON(PRESS, FIRST), ON(PRESS, SECOND), ON(PRESS, THIRD),
                                  ON(POINT, THIRD)};
    const char *const shows[] = {
        in_frame(2, outlined(175, 136, 122, 504, 5, ACCENT)),
        in_frame(2, outlined(42, 136, 121, 504, 3, SELECTION)),
        in_frame(3, outlined(309, 136, 121, 504, 5, ACCENT)),
        in_frame(3, written("colour 1 of 3", 890, 126, 16, TEXT)),
        in_frame(4, written("colour 3 of 3", 890, 126, 16, TEXT)),
        in_frame(4, written("sky", 890, 150, 8, TEXT)),
        in_frame(4, written("sky", 309, 644, 8, DIM)),
    };
    check_one_step(script, COUNT(script), 4, SKY_MOVED, shows, COUNT(shows));
}

/* Let go where no swatch is, or on its own, or after Ctrl+Z in the middle. A button that it ends on
   does nothing. */
static void check_a_drag_can_come_to_nothing(void) {
    static const held script[] = {
        ON(PRESS, FIRST),
        ON(PRESS, SECOND),
        POINT(600, 300),
        ON(PRESS, FIRST),
        ON(PRESS, SECOND),
        ON(POINT, FIRST),
        ON(PRESS, FIRST),
        ON(POINT, DELETE),
        ON(PRESS, FIRST),
        {.frames = 1,
         .pointer = {.position = {SECOND}, .over = true, .down = 1u << LUDO_POINTER_LEFT},
         .keys = undo,
         .key_count = 2},
        ON(PRESS, SECOND),
        ON(POINT, SECOND),
        WAIT(1),
    };
    const char *const shows[] = {in_frame(13, written("colour 1 of 3", 890, 126, 16, TEXT))};
    const play how = {.frames = 14,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = three,
                      .change_count = COUNT(three),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(is_left(THREE_SLOTS, 0));
    LUDO_CHECK(
        never_does("tools.ludo", how, in_frame(11, outlined(175, 136, 122, 504, 5, ACCENT))));
}

/* Each is a step, and the slot stays selected. */
static void check_keys_move_a_slot(void) {
    static const held script[] = {KEYS(alt_left),  KEYS(right_alone), KEYS(alt_right),
                                  KEYS(alt_right), KEYS(alt_right),   KEYS(undo)};
    const char *const shows[] = {
        in_frame(4, written("colour 1 of 3", 890, 126, 16, TEXT)),
        in_frame(5, written("colour 2 of 3", 890, 126, 16, TEXT)),
        in_frame(5, written("sky", 890, 150, 8, TEXT)),
        in_frame(7, written("colour 3 of 3", 890, 126, 16, TEXT)),
        in_frame(10, written("colour 3 of 3", 890, 126, 16, TEXT)),
        in_frame(11, written("colour 2 of 3", 890, 126, 16, TEXT)),
    };
    play how = {.frames = 10,
                .script = script,
                .script_count = COUNT(script),
                .changes = three,
                .change_count = COUNT(three),
                .shows = shows,
                .show_count = COUNT(shows) - 1};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(is_left(SKY_MOVED, 2));
    how.frames = 12;
    how.show_count = COUNT(shows);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 3);
}

/* By a row, where there is one: Rooftops' ten slots are in three. */
static void check_keys_move_a_slot_by_a_row(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {KEYS(alt_up), KEYS(alt_down), KEYS(alt_down), KEYS(alt_down),
                                  KEYS(alt_up)};
    const char *const shows[] = {
        in_frame(2, written("colour 1 of 10", 890, 126, 16, TEXT)),
        in_frame(3, written("colour 5 of 10", 890, 126, 16, TEXT)),
        in_frame(3, written("black", 890, 150, 8, TEXT)),
        in_frame(5, written("colour 9 of 10", 890, 126, 16, TEXT)),
        in_frame(7, written("colour 9 of 10", 890, 126, 16, TEXT)),
        in_frame(9, written("colour 5 of 10", 890, 126, 16, TEXT)),
    };
    const play how = {.frames = 10,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 3);
}

/* ---- A file that is read-only --------------------------------------------------------------- */

static void check_a_read_only_list_stays(void) {
    static const file_change folder[] = {
        {.path = "palette.ludo", .text = THREE_SLOTS "const MINE: f32 = 1.0\n"}, THE_LIBRARY};
    static const struct {
        held script[3];
        unsigned says; /* from this frame on */
    } tries[] = {
        {{ON(CLICK, ADD)}, 2},    {{ON(CLICK, INSERT)}, 2},
        {{ON(CLICK, DELETE)}, 2}, {{ON(CLICK, NAME)}, 1},
        {{KEYS(alt_right)}, 1},   {{ON(PRESS, FIRST), ON(PRESS, SECOND), ON(POINT, SECOND)}, 2},
    };
    for (size_t i = 0; i < COUNT(tries); i++) {
        const char *const shows[] = {
            in_frame(tries[i].says,
                     written("palette.ludo is read-only. Nothing can be", 850, 654, 8, TEXT)),
            in_frame(4, written("colour 1 of 3", 890, 126, 16, TEXT)),
            in_frame(4, written("Insert", 1021, 570, 16, MUTED)),
        };
        const play how = {.frames = 4,
                          .script = tries[i].script,
                          .script_count = COUNT(tries[i].script),
                          .changes = folder,
                          .change_count = COUNT(folder),
                          .shows = shows,
                          .show_count = COUNT(shows)};
        LUDO_CHECK(plays(&how));
        LUDO_CHECK(left_behind.writes == 0);
    }
    /* Looking at a slot is no try. */
    static const held click[] = {ON(CLICK, SECOND)};
    const char *const shows[] = {in_frame(2, written("colour 2 of 3", 890, 126, 16, TEXT))};
    const play how = {.frames = 3,
                      .script = click,
                      .script_count = COUNT(click),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("tools.ludo", how, "Nothing can be"));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_palettes_here_are_ludos();
    check_a_slot_is_added_at_the_end();
    check_a_slot_is_inserted_after_the_selected();
    check_a_slot_is_deleted();
    check_one_slot_stays();
    check_there_are_256_slots_at_most();
    check_a_slot_is_renamed();
    check_a_name_is_refused_as_it_is_typed();
    check_a_name_that_will_not_do_is_not_entered();
    check_undo_says_which_name_is_gone();
    check_the_same_name_is_no_change();
    check_a_slot_is_dragged();
    check_a_drag_can_come_to_nothing();
    check_keys_move_a_slot();
    check_keys_move_a_slot_by_a_row();
    check_a_read_only_list_stays();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
