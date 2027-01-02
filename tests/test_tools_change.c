/* Changing a colour by its hex value: the palette with its history, the file that is written, the
   text field, and what the tools say when something cannot be done. */
#include "test.h"
#include "tools_play.h"

#include <string.h>

static void check_a_palette_keeps_its_history(void) {
    static const char *const shows[] = {"line='a palette's history is as it should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("palette_document.ludo", &how));
}

/* ---- The text field --------------------------------------------------------------------- */

enum { BACK = 0x1e1e1e, TEXT = 0xd4d4d4, ACCENT = 0x569cd6 };

static const ludo_key enter[] = {LUDO_KEY_ENTER};
static const ludo_key keypad_enter[] = {LUDO_KEY_KEYPAD_ENTER};
static const ludo_key escape[] = {LUDO_KEY_ESCAPE};
static const ludo_key backspace[] = {LUDO_KEY_BACKSPACE};
static const ludo_key delete[] = {LUDO_KEY_DELETE};
static const ludo_key left_arrow[] = {LUDO_KEY_LEFT};
static const ludo_key right_arrow[] = {LUDO_KEY_RIGHT};
static const ludo_key home[] = {LUDO_KEY_HOME};
static const ludo_key end[] = {LUDO_KEY_END_KEY};
static const ludo_key letter_a[] = {LUDO_KEY_A};

/* `list` held for some frames. */
#define HOLD(list, n) {.frames = (n), .keys = (list), .key_count = COUNT(list)}

/* tests/text_field.ludo, whose field is at 100, 100 and begins with "blå". */
static bool field_plays(const held *script, size_t script_count, unsigned frames,
                        const char *const *shows, size_t show_count) {
    const play how = {.frames = frames,
                      .script = script,
                      .script_count = script_count,
                      .shows = shows,
                      .show_count = show_count};
    return plays_file("text_field.ludo", &how);
}

/* The press opens it with all its text selected, so that typing replaces it. */
static void check_a_field_takes_text(void) {
    static const held script[] = {CLICK(110, 110), TYPE("h"), TYPE("ø i"), KEYS(enter), TYPE("x")};
    const char *const shows[] = {
        in_frame(1, filled(100, 100, 200, 30, BACK)),
        in_frame(1, outlined(100, 100, 200, 30, 1, ACCENT)),
        in_frame(1, filled(108, 105, 48, 20, ACCENT)),
        in_frame(1, written("bl\\xc3\\xa5", 108, 107, 16, BACK)),
        in_frame(3, written("h", 108, 107, 16, TEXT)),
        in_frame(3, filled(123, 105, 2, 20, ACCENT)),
        in_frame(4, filled(171, 105, 2, 20, ACCENT)),
        in_frame(5, "print\tline='h\\xc3\\xb8 i'"),
    };
    LUDO_CHECK(field_plays(script, COUNT(script), 8, shows, COUNT(shows)));
    const play how = {.frames = 8, .script = script, .script_count = COUNT(script)};
    LUDO_CHECK(never_does("text_field.ludo", how, "text='x'"));
}

/* Backspace and Delete take all of a selected text, and otherwise a letter, which may have two
   bytes. */
static void check_a_field_is_edited_at_its_caret(void) {
    static const held script[] = {
        CLICK(110, 110),   KEYS(end),       KEYS(backspace),  TYPE("c"), /* blc */
        KEYS(home),        TYPE("å"),       KEYS(delete),                /* ålc */
        KEYS(right_arrow), TYPE("d"),       KEYS(left_arrow), KEYS(left_arrow),
        KEYS(left_arrow),  KEYS(backspace), /* åldc */
        KEYS(enter),
    };
    const char *const shows[] = {"print\tline='\\xc3\\xa5ldc'"};
    LUDO_CHECK(field_plays(script, COUNT(script), 30, shows, COUNT(shows)));
    static const held emptied[] = {CLICK(110, 110), KEYS(delete), TYPE("no"), KEYS(keypad_enter)};
    static const char *const no[] = {"print\tline='no'"};
    LUDO_CHECK(field_plays(emptied, COUNT(emptied), 10, no, COUNT(no)));
}

/* A press in the text puts the caret at the nearest place between two letters. */
static void check_a_press_moves_the_caret(void) {
    static const held script[] = {CLICK(110, 110), CLICK(131, 115), TYPE("1"),
                                  CLICK(133, 115), TYPE("2"),       KEYS(enter)};
    static const char *const shows[] = {"print\tline='b12l\\xc3\\xa5'"};
    LUDO_CHECK(field_plays(script, COUNT(script), 12, shows, COUNT(shows)));
}

/* Eleven letters fit in the box. The caret stays in it, and a press finds the letter that it is on.
 */
static void check_a_long_text_moves_in_its_field(void) {
    static const held script[] = {CLICK(110, 110), TYPE("abcdefghijklm"), KEYS(home),
                                  KEYS(end),       CLICK(110, 110),       TYPE("1"),
                                  KEYS(enter)};
    const char *const shows[] = {
        in_frame(3, written("cdefghijklm", 108, 107, 16, TEXT)),
        in_frame(3, filled(283, 105, 2, 20, ACCENT)),
        in_frame(4, written("abcdefghijk", 108, 107, 16, TEXT)),
        "print\tline='ab1cdefghijklm'",
    };
    LUDO_CHECK(field_plays(script, COUNT(script), 12, shows, COUNT(shows)));
}

/* Held down, Backspace works again after half a second and then ten times in half a second. */
static void check_a_held_key_works_again(void) {
    static const held script[] = {CLICK(110, 110), TYPE("abcdefghijkl"), HOLD(backspace, 37),
                                  WAIT(1), KEYS(enter)};
    static const char *const shows[] = {"print\tline='abcdefgh'"};
    LUDO_CHECK(field_plays(script, COUNT(script), 45, shows, COUNT(shows)));
}

/* Each letter by itself, also where a slow frame has several. What is refused leaves the text and
   the caret, or the selection, as they were, with the reason until something else is typed. */
static void check_a_letter_is_refused_as_it_is_typed(void) {
    static const held script[] = {CLICK(110, 110), TYPE("z"), TYPE("azb"), TYPE("z"),
                                  WAIT(1),         TYPE("c"), KEYS(enter)};
    const char *const shows[] = {
        in_frame(3, filled(108, 105, 48, 20, ACCENT)),
        in_frame(3, "fill_text\ttarget=3\ttext='no z'"),
        in_frame(4, written("ab", 108, 107, 16, TEXT)),
        in_frame(6, "fill_text\ttarget=3\ttext='no z'"),
        in_frame(7, "fill_text\ttarget=3\ttext=''"),
        in_frame(8, "print\tline='abc'"),
    };
    LUDO_CHECK(field_plays(script, COUNT(script), 10, shows, COUNT(shows)));
}

/* Enter leaves it open when the text will not do. */
static void check_a_field_stays_open_when_the_text_will_not_do(void) {
    static const held script[] = {CLICK(110, 110), TYPE("a"), KEYS(enter), TYPE("b"), KEYS(enter)};
    const char *const shows[] = {
        in_frame(5, "fill_text\ttarget=3\ttext='too short'"),
        in_frame(5, written("a", 108, 107, 16, TEXT)),
        in_frame(7, "print\tline='ab'"),
    };
    LUDO_CHECK(field_plays(script, COUNT(script), 9, shows, COUNT(shows)));
}

/* Escape and a press elsewhere close it with nothing entered. The press does what it does there. */
static void check_a_field_can_be_left(void) {
    static const held left_by_key[] = {CLICK(110, 110), TYPE("ab"),  KEYS(escape),
                                       TYPE("c"),       KEYS(enter), HOLD(letter_a, 1)};
    static const held left_by_press[] = {CLICK(110, 110), TYPE("ab"), CLICK(110, 210), KEYS(enter)};
    const char *const shortcut[] = {in_frame(9, "print\tline='a shortcut'")};
    const char *const button[] = {in_frame(4, "print\tline='button'")};
    play how = {.frames = 10,
                .script = left_by_key,
                .script_count = COUNT(left_by_key),
                .shows = shortcut,
                .show_count = 1};
    LUDO_CHECK(never_does("text_field.ludo", how, "print\tline='ab"));
    how.script = left_by_press;
    how.script_count = COUNT(left_by_press);
    how.shows = button;
    LUDO_CHECK(never_does("text_field.ludo", how, "print\tline='ab"));
}

/* While it is open, a letter is no shortcut, a shortcut is no letter, and what lies under its box
   hears nothing. */
static void check_a_field_has_the_keys_and_its_place(void) {
    static const ludo_key control_a[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_A};
    static const ludo_key alt_gr_a[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_RIGHT_ALT, LUDO_KEY_A};
    static const held script[] = {
        CLICK(110, 110), {.frames = 1, .keys = letter_a, .key_count = 1, .text = "a"},
        WAIT(1),         {.frames = 1, .keys = control_a, .key_count = 2, .text = "b"},
        WAIT(1),         {.frames = 1, .keys = alt_gr_a, .key_count = 3, .text = "c"},
        CLICK(120, 110), KEYS(enter),
    };
    const char *const shows[] = {"print\tline='ac'"};
    const play how = {.frames = 14,
                      .script = script,
                      .script_count = COUNT(script),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("text_field.ludo", how, "print\tline='a shortcut'"));
    LUDO_CHECK(never_does("text_field.ludo", how, in_frame(8, "print\tline='under'")));
}

/* ---- Changing a colour ------------------------------------------------------------------- */

enum { DIM = 0xbcbcbc, DANGER = 0xe06c6c, ORANGE = 0xf0a050, DARK_BLUE = 0x1d2b53 };

static const ludo_key undo[] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};

/* Rooftops' second and first slot, and where the hex value of the selected one is. */
#define SELECT_DARK_BLUE CLICK(200, 200)
#define SELECT_BLACK CLICK(60, 200)
#define OPEN_HEX CLICK(960, 310)
/* Eight frames: the click on the slot, the one on the field, the text, Enter and its release, and
   one more. */
#define SET(select, words) select, OPEN_HEX, TYPE(words), KEYS(enter), WAIT(1)

/* Rooftops' palette.ludo with other text in place of `from`, as the tools are to write it. */
static const char *rooftops_with(const char *from, const char *to) {
    static char text[8192];
    const char *at = strstr(rooftops(), from);
    LUDO_CHECK(at != NULL);
    if (at != NULL) {
        (void)snprintf(text, sizeof text, "%.*s%s%s", (int)(at - rooftops()), rooftops(), to,
                       at + strlen(from));
    }
    return text;
}

#define DARK_BLUE_ROW "painted = 0x1d2b53, colour = 0x1d2b53"

static bool tools_play(const held *script, size_t script_count, unsigned frames,
                       const file_change *folder, size_t folder_count, const char *const *shows,
                       size_t show_count) {
    const play how = {.frames = frames,
                      .script = script,
                      .script_count = script_count,
                      .changes = folder,
                      .change_count = folder_count,
                      .shows = shows,
                      .show_count = show_count};
    return plays(&how);
}

static void check_a_hex_value_changes_the_slot_and_the_file(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {SET(SELECT_DARK_BLUE, "f0a050")};
    const char *const shows[] = {
        in_frame(3, outlined(950, 298, 120, 30, 1, ACCENT)),
        in_frame(3, written("1d2b53", 958, 305, 16, BACK)),
        in_frame(5, written("f0a050", 958, 305, 16, TEXT)),
        in_frame(5, filled(175, 136, 122, 150, DARK_BLUE)),
        in_frame(6, filled(175, 136, 122, 150, ORANGE)),
        in_frame(6, filled(267, 136, 30, 150, DARK_BLUE)), /* as it was painted */
        in_frame(6, filled(890, 164, 170, 90, ORANGE)),
        in_frame(6, "write_file\tfolder=1\tpath='palette.ludo'"),
        in_frame(7, written("f0a050", 958, 305, 16, TEXT)),
    };
    LUDO_CHECK(tools_play(script, COUNT(script), 10, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
    LUDO_CHECK(strcmp(left_behind.palette,
                      rooftops_with(DARK_BLUE_ROW, "painted = 0x1d2b53, colour = 0xf0a050")) == 0);
    LUDO_CHECK(is_taken_by_ludo(left_behind.palette));
}

/* Each change is a step. Undoing writes the file too, which has the same bytes at the end, and
   shows the slot that it changed. */
static void check_undo_takes_back_one_change_after_the_other(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held changes[] = {
        SET(SELECT_DARK_BLUE, "f0a050"), /* to frame 8 */
        SET(SELECT_BLACK, "111111"),     /* to frame 16 */
        SELECT_DARK_BLUE,
        KEYS(undo), /* in frame 19 */
        KEYS(undo),
        KEYS(undo), /* and 21, and 23, with nothing left */
    };
    const char *const shows[] = {
        in_frame(18, written("slot 2 of 10", 890, 130, 16, TEXT)),
        in_frame(18, filled(42, 136, 121, 150, 0x111111)),
        in_frame(19, filled(42, 136, 121, 150, 0)),
        in_frame(19, filled(175, 136, 122, 150, ORANGE)),
        in_frame(19, written("slot 1 of 10", 890, 130, 16, TEXT)),
        in_frame(21, filled(175, 136, 122, 150, DARK_BLUE)),
        in_frame(21, written("slot 2 of 10", 890, 130, 16, TEXT)),
    };
    LUDO_CHECK(tools_play(changes, COUNT(changes), 19, folder, COUNT(folder), shows, 5));
    LUDO_CHECK(left_behind.writes == 3);
    LUDO_CHECK(strcmp(left_behind.palette,
                      rooftops_with(DARK_BLUE_ROW, "painted = 0x1d2b53, colour = 0xf0a050")) == 0);
    LUDO_CHECK(tools_play(changes, COUNT(changes), 26, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 4);
    LUDO_CHECK(strcmp(left_behind.palette, rooftops()) == 0);
}

/* The same colour, in capitals and with a #, a value that is left with Escape, and one that is left
   for another slot. */
static void check_what_changes_nothing_is_not_written(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {SET(SELECT_DARK_BLUE, "#1D2B53"),
                                  OPEN_HEX,
                                  TYPE("f0a050"),
                                  KEYS(escape),
                                  OPEN_HEX,
                                  TYPE("f0a050"),
                                  SELECT_BLACK,
                                  KEYS(enter),
                                  KEYS(undo)};
    const char *const shows[] = {
        in_frame(5, written("1D2B53", 958, 305, 16, TEXT)),
        in_frame(19, written("slot 1 of 10", 890, 130, 16, TEXT)),
        in_frame(19, written("000000", 958, 305, 16, TEXT)),
    };
    LUDO_CHECK(tools_play(script, COUNT(script), 25, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 0);
}

static void check_what_is_no_hex_value_is_refused_as_it_is_typed(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {
        SELECT_DARK_BLUE, OPEN_HEX,  TYPE("f0"),  TYPE("g"),
        TYPE("-"),        TYPE("#"), TYPE("a05"), KEYS(enter), /* in frame 10 */
        TYPE("0"),        TYPE("1"), KEYS(enter),
    };
    const char *const shows[] = {
        in_frame(6, written("f0", 958, 305, 16, TEXT)),
        in_frame(6, written("a colour has only digits 0 to 9 and a to f", 890, 334, 8, DANGER)),
        in_frame(7, written("f0", 958, 305, 16, TEXT)),
        in_frame(8, written("f0", 958, 305, 16, TEXT)),
        in_frame(9, written("", 890, 334, 8, DANGER)),
        in_frame(11, written("f0a05", 958, 305, 16, TEXT)),
        in_frame(11, written("a colour has six digits, such as f0a050", 890, 334, 8, DANGER)),
        in_frame(13, written("f0a050", 958, 305, 16, TEXT)),
        in_frame(13, written("a colour has six digits at most", 890, 334, 8, DANGER)),
        in_frame(14, filled(175, 136, 122, 150, ORANGE)),
    };
    LUDO_CHECK(tools_play(script, COUNT(script), 17, folder, COUNT(folder), shows, COUNT(shows)));
    LUDO_CHECK(left_behind.writes == 1);
}

/* The keys are the field's: Ctrl+Z while it is open undoes nothing. */
static void check_a_shortcut_waits_for_the_text_field(void) {
    const file_change folder[] = {ROOFTOPS, THE_LIBRARY};
    static const held script[] = {SET(SELECT_DARK_BLUE, "f0a050"), OPEN_HEX, KEYS(undo)};
    LUDO_CHECK(tools_play(script, COUNT(script), 14, folder, COUNT(folder), NULL, 0));
    LUDO_CHECK(left_behind.writes == 1);
}

/* ---- A file that cannot be written ------------------------------------------------------- */

/* The window keeps the change and says that it is not saved. The next one is written with it. */
static void check_a_write_that_fails_is_tried_again_at_the_next(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.failing_writes = LUDO_FILE_FAILED}, {.frame = 12}};
    static const held script[] = {SET(SELECT_DARK_BLUE, "f0a050"), WAIT(4),
                                  SET(SELECT_BLACK, "111111")};
    const char *const shows[] = {
        in_frame(6, filled(175, 136, 122, 150, ORANGE)),
        in_frame(7, written("not saved", 890, 99, 16, DANGER)),
        in_frame(17, filled(175, 136, 122, 150, ORANGE)),
        in_frame(17, written("not saved", 890, 99, 16, DANGER)),
        in_frame(18, filled(42, 136, 121, 150, 0x111111)),
    };
    play how = {.frames = 11,
                .script = script,
                .script_count = COUNT(script),
                .changes = folder,
                .change_count = COUNT(folder) - 1,
                .shows = shows,
                .show_count = 2};
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 1 && strcmp(left_behind.palette, rooftops()) == 0);
    how.frames = 20;
    how.change_count = COUNT(folder);
    how.show_count = COUNT(shows);
    LUDO_CHECK(
        never_does("tools.ludo", how, in_frame(19, written("not saved", 890, 99, 16, DANGER))));
    LUDO_CHECK(left_behind.writes == 2);
    LUDO_CHECK(strstr(left_behind.palette, "colour = 0x111111") != NULL);
    LUDO_CHECK(strstr(left_behind.palette, "painted = 0x1d2b53, colour = 0xf0a050") != NULL);
}

/* Undoing is a change as any other: it is written, and the file has what it had. */
static void check_undo_after_a_write_that_failed(void) {
    const file_change folder[] = {
        ROOFTOPS, THE_LIBRARY, {.failing_writes = LUDO_FILE_FAILED}, {.frame = 8}};
    static const held script[] = {SET(SELECT_DARK_BLUE, "f0a050"), KEYS(undo)};
    const char *const shows[] = {in_frame(8, written("not saved", 890, 99, 16, DANGER))};
    const play how = {.frames = 12,
                      .script = script,
                      .script_count = COUNT(script),
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(
        never_does("tools.ludo", how, in_frame(10, written("not saved", 890, 99, 16, DANGER))));
    LUDO_CHECK(left_behind.writes == 2 && strcmp(left_behind.palette, rooftops()) == 0);
}

/* ---- A file that is read-only -------------------------------------------------------------- */

/* The field does not open and there is nothing to undo. Each says so in a message, which passes. */
static void check_a_read_only_file_refuses_every_change(void) {
    static const char file[] = "use \"nekomata\"\npub const SLOTS: [1]nekomata.PaletteSlot = {\n"
                               "  { name = \"sky\", colour = 0x123456 },\n}\n"
                               "const MINE: f32 = 1.0\n";
    static const file_change folder[] = {{.path = "palette.ludo", .text = file}, THE_LIBRARY};
    static const held by_mouse[] = {WAIT(1), OPEN_HEX, TYPE("f0a050"), KEYS(enter)};
    static const held by_key[] = {WAIT(1), KEYS(undo)};
    const char *const shows[] = {
        in_frame(2, filled(840, 644, 410, 50, 0x333333)),
        in_frame(2, written("palette.ludo is read-only. Nothing can be", 850, 654, 8, TEXT)),
        in_frame(2, written("changed here.", 850, 666, 8, TEXT)),
        in_frame(5, written("123456", 958, 305, 16, TEXT)),
        in_frame(240, filled(840, 644, 410, 50, 0x333333)),
    };
    play how = {.frames = 245,
                .script = by_mouse,
                .script_count = COUNT(by_mouse),
                .changes = folder,
                .change_count = COUNT(folder),
                .shows = shows,
                .show_count = COUNT(shows)};
    LUDO_CHECK(never_does("tools.ludo", how, in_frame(244, filled(840, 644, 410, 50, 0x333333))));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, file) == 0);
    how.script = by_key;
    how.script_count = COUNT(by_key);
    LUDO_CHECK(plays(&how));
    LUDO_CHECK(left_behind.writes == 0 && strcmp(left_behind.palette, file) == 0);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_palette_keeps_its_history();
    check_a_field_takes_text();
    check_a_field_is_edited_at_its_caret();
    check_a_press_moves_the_caret();
    check_a_long_text_moves_in_its_field();
    check_a_held_key_works_again();
    check_a_letter_is_refused_as_it_is_typed();
    check_a_field_stays_open_when_the_text_will_not_do();
    check_a_field_can_be_left();
    check_a_field_has_the_keys_and_its_place();
    check_a_hex_value_changes_the_slot_and_the_file();
    check_undo_takes_back_one_change_after_the_other();
    check_what_changes_nothing_is_not_written();
    check_what_is_no_hex_value_is_refused_as_it_is_typed();
    check_a_shortcut_waits_for_the_text_field();
    check_a_write_that_fails_is_tried_again_at_the_next();
    check_undo_after_a_write_that_failed();
    check_a_read_only_file_refuses_every_change();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
