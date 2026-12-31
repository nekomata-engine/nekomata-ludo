/* What a running game does with the library when a file of it is saved: the runner and the compiler
   that players have, over ludo's made-up host and clock (made_up_host.h in its src/driver/tests/).
   `make check` puts a copy of libs/ in the folder that this is given. */
#include "driver/engine.h"
#include "driver/run.h"
#include "ludo_compiler.h"
#include "made_up_host.h"
#include "test.h"

#include <string.h>

static const char *folder;

/* A file of the folder. The text is good until the next call. */
static const char *at(const char *name) {
    static char path[512];
    (void)snprintf(path, sizeof path, "%s/%s", folder, name);
    return path;
}

static void save(const char *name, const char *text) { LUDO_CHECK(save_file(at(name), text)); }

/* Plays on until a save was seen and has settled, and says whether this is all that was printed. */
static bool goes_on_to_print(runner *r, const char *expected) {
    for (const int until = host.shown + 30; host.shown < until && run_status(r) == 0;) {
        LUDO_CHECK(run_turn(r));
        host.now += SECOND / 60 + 1;
    }
    const bool is = strcmp(host.printed, expected) == 0;
    if (!is) {
        (void)fprintf(stderr, "printed: %s\nand not: %s\n", host.printed, expected);
    }
    return is;
}

#define PALETTE(first)                                                                             \
    "use \"nekomata\"\npub const SLOTS: [2]nekomata.PaletteSlot = {\n"                             \
    "  { name = \"coat\", painted = 1, colour = " first " },\n"                                    \
    "  { name = \"scarf\", painted = 2, colour = 7 },\n}\n"

/* Sprites follow their palette, after a save of the palette and after one of the PNG. The made-up
   host paints every pixel of a PNG in its version: 0x000001, and 0x000002 once edited. */
static void check_sprites_follow_their_palette(void) {
    ludo_arena kept = {0};
    save("cat.png", PICTURE "2x2");
    save("palette.ludo", PALETTE("1"));
    save("main.ludo",
         "use \"nekomata\"\nuse \"./palette.ludo\"\nextern image cat = \"cat.png\"\n"
         "persist cats: !nekomata.Recoloured = nekomata.recoloured(cat, palette.SLOTS)\n"
         "persist seen: !u32 = 0\n"
         "frame(screen: !Target, scratch: !Scratch)\n"
         "  cats!.follow(cat, palette.SLOTS)\n  pixels := cats.image.read_pixels()\n"
         "  now := pixels[pixels.len - 1] & 0xffffff\n  return if now == seen\n"
         "  seen! = now\n  text: ![64]u8 = { [_] = 0 }\n"
         "  $.print(format(text!, \"{} of {}\", pixels.len, now))\nend\n");
    host = (ludo_platform){.now = 5 * SECOND, .shortest = UINT64_MAX, .has_slots = true};
    host.stub.memory = &kept;
    runner *r = run_open(at("main.ludo"), NULL, 0, RUN_FILES_BY_PATH, &compiled);
    LUDO_CHECK(goes_on_to_print(r, "4 of 1 "));
    save("palette.ludo", PALETTE("9"));
    LUDO_CHECK(goes_on_to_print(r, "4 of 1 4 of 9 "));
    save("cat.png", PICTURE "3x5");
    LUDO_CHECK(goes_on_to_print(r, "4 of 1 4 of 9 15 of 7 "));
    LUDO_CHECK(host.stub.pixel_images.count == 1);
    LUDO_CHECK(run_close(r) == 0);
    ludo_arena_destroy(&kept);
}

int main(int argc, char **argv) {
    if (argc != 2 || !ludo_compiler_runs_here()) {
        (void)fputs("usage: play_reload FOLDER, on Linux on x86-64\n", stderr);
        return 2;
    }
    folder = argv[1];
    check_sprites_follow_their_palette();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
