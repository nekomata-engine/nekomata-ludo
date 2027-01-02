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

int main(int argc, char **argv) {
    if (!tools_begin(argc, argv)) {
        return 2;
    }
    check_a_palette_keeps_its_history();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
