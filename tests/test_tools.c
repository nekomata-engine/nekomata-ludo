/* The tools window: what the Palette tab shows of a game's folder, and its controls. What can be
   changed there has a program of its own for each part, test_tools_*.c. */
#include "test.h"
#include "tools_play.h"

static void check_the_palettes_file_is_read(void) {
    static const char *const shows[] = {"line='the palette's file is read as it should be'"};
    static const play how = {.shows = shows, .show_count = COUNT(shows)};
    LUDO_CHECK(plays_file("palette_file.ludo", &how));
}

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_the_palettes_file_is_read();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
