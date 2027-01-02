/* What the tools read as an animation file and write, and how they change one. */
#include "test.h"
#include "tools_play.h"

/* tests/animation_file.ludo. */
static void check_an_animation_file_is_read_and_written(void) {
    static const char *const shows[] = {
        "line='an animation file is read and written as it should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("animation_file.ludo", &how));
}

/* tests/animation_document.ludo. */
static void check_whole_animations_are_changed(void) {
    static const char *const shows[] = {"line='whole animations are changed as they should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("animation_document.ludo", &how));
}

/* tests/animation_blocks.ludo. */
static void check_single_frames_are_changed(void) {
    static const char *const shows[] = {"line='the blocks are changed as they should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("animation_blocks.ludo", &how));
}

/* tests/animation_drag.ludo. */
static void check_no_drag_is_left_open(void) {
    static const char *const shows[] = {"line='no drag is left open'"};
    static const play how = {.frames = 1, .shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("animation_drag.ludo", &how));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_an_animation_file_is_read_and_written();
    check_whole_animations_are_changed();
    check_single_frames_are_changed();
    check_no_drag_is_left_open();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
