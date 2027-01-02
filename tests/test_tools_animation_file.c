/* What the tools read as an animation file. */
#include "test.h"
#include "tools_play.h"

/* tests/animation_file.ludo. */
static void check_an_animation_file_is_read(void) {
    static const char *const shows[] = {"line='an animation file is read as it should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("animation_file.ludo", &how));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_an_animation_file_is_read();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
