/* What every editor shares, without a palette: the file that is open, and what undo keeps. */
#include "test.h"
#include "tools_play.h"

/* tests/changes.ludo. */
static void check_a_document_keeps_its_history(void) {
    static const char *const shows[] = {"line='a number's history is as it should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("changes.ludo", &how));
}

#define A "letters/a.ludo"
#define OTHER "letters/other.ludo"
#define LONG "letters/a_name_that_is_far_too_long_for_a_message_of_the_tools_window.ludo"
#define WRITES(path, bytes) "write_file\tfolder=1\tpath='" path "'\tbytes='" bytes "'"

/* tests/open_file.ludo, which goes from one file to another and back. */
static void check_an_editor_goes_from_file_to_file(void) {
    static const file_change folder[] = {
        {.path = A, .text = "a"},
        {.path = OTHER, .text = "o"},
        {.frame = 3, .path = A, .text = "c"},
        {.frame = 5, .path = A, .text = "d"},
        {.frame = 6, .path = OTHER, .text = "X"},
        {.frame = 7, .path = OTHER},
        {.frame = 9, .failing = LUDO_FILE_FAILED},
        {.frame = 10},
        {.frame = 11, .failing_writes = LUDO_FILE_FAILED},
        {.frame = 12},
        {.frame = 14, .path = LONG, .text = "m"},
        {.frame = 15, .path = OTHER, .text = "o"},
        {.frame = 17, .failing_deletes = LUDO_FILE_FAILED, .failing_renames = LUDO_FILE_FAILED},
    };
    const char *const shows[] = {
        in_frame(2, WRITES(A, "b")),     in_frame(4, WRITES(OTHER, "p")),
        in_frame(11, WRITES(A, "e")),    in_frame(12, WRITES(A, "f")),
        in_frame(13, WRITES(LONG, "n")), "line='each file had its own'",
    };
    const play how = {.frames = 17,
                      .changes = folder,
                      .change_count = COUNT(folder),
                      .shows = shows,
                      .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("open_file.ludo", &how));
    LUDO_CHECK(left_behind.writes == 7);
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_document_keeps_its_history();
    check_an_editor_goes_from_file_to_file();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
