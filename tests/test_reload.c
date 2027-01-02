/* What a running game does with the library when a file of it is saved: the runner and the compiler
   that players have, over ludo's made-up host and clock (made_up_host.h in its src/driver/tests/).
   `make check` puts a copy of libs/ in the folder that this is given. */
#define _POSIX_C_SOURCE 200809L /* dup */

#include "driver/engine.h"
#include "driver/run.h"
#include "ludo_compiler.h"
#include "made_up_host.h"
#include "slot_palettes.h"
#include "test.h"

#include <string.h>
#include <unistd.h>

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

/* ---- After the tools changed the list of slots ------------------------------------------ */

/* Goes one to the right in each frame. It prints each of three colours when that differs from the
   frame before: a pixel of the recoloured sprite, and two that it asks for by their names. Its top
   level runs again with each reload. */
#define GAME(sun)                                                                                  \
    "use \"nekomata\"\nuse \"./palette.ludo\"\nextern image cat = \"cat.png\"\n"                   \
    "persist cats: !nekomata.Recoloured = nekomata.recoloured(cat, palette.SLOTS)\n"               \
    "persist seen: ![3]u32 = { [_] = 0 }\npersist x: !f32 = 0.0\n"                                 \
    "$.print(\"starts\")\n"                                                                        \
    "fn number(c: $.Color) -> u32\n  c.r as u32 * 65536 + c.g as u32 * 256 + c.b as u32\nend\n"    \
    "frame(screen: !Target, scratch: !Scratch)\n  cats!.follow(cat, palette.SLOTS)\n  x! += 1.0\n" \
    "  screen!.fill_rect({ position = $.vec2(x, 0.0), size = $.vec2(9.0, 9.0),\n"                  \
    "                      paint = palette." sun "() })\n"                                         \
    "  pixel := cats.image.read_pixels()[0] & 0xffffff\n"                                          \
    "  now: [3]u32 = { pixel, number(palette.sky()), number(palette." sun "()) }\n"                \
    "  for i in 0..<now.len do\n    text: ![64]u8 = { [_] = 0 }\n"                                 \
    "    $.print(format(text!, \"{}: {}\", i, now[i])) if now[i] != seen[i]\n"                     \
    "  end\n  seen! = now\nend\n"

#define ON_THE_SCREEN "0: 1193046 1: 1193046 2: 16772135 "

static runner *play_three_slots(ludo_arena *kept) {
    save("cat.png", PICTURE "2x2");
    save("palette.ludo", THREE_SLOTS);
    save("main.ludo", GAME("sun"));
    host = (ludo_platform){.now = 5 * SECOND, .shortest = UINT64_MAX, .has_slots = true};
    host.stub.memory = kept;
    return run_open(at("main.ludo"), NULL, 0, RUN_FILES_BY_PATH, &compiled);
}

/* The new list plays, and no frame differs from the one before the save. */
static void check_a_moved_slot_changes_nothing_on_the_screen(void) {
    static const char *const same[] = {SKY_MOVED, ONE_ADDED, ONE_INSERTED, THREE_SLOTS};
    char expected[256] = "starts " ON_THE_SCREEN;
    ludo_arena kept = {0};
    runner *r = play_three_slots(&kept);
    LUDO_CHECK(goes_on_to_print(r, expected));
    for (size_t i = 0; i < sizeof same / sizeof same[0]; i++) {
        save("palette.ludo", same[i]);
        (void)strncat(expected, "starts ", sizeof expected - strlen(expected) - 1);
        LUDO_CHECK(goes_on_to_print(r, expected));
        LUDO_CHECK(host.overlay[0] == '\0');
    }
    LUDO_CHECK(run_close(r) == 0);
    ludo_arena_destroy(&kept);
}

/* What is said on stderr while it plays on, up to `size`. */
static bool goes_on_quietly_to_print(runner *r, const char *expected, char *told, size_t size) {
    char path[512];
    (void)snprintf(path, sizeof path, "%s", at("stderr"));
    (void)fflush(stderr);
    const int real = dup(STDERR_FILENO);
    LUDO_CHECK(real >= 0 && freopen(path, "wb", stderr) != NULL);
    const bool is = goes_on_to_print(r, expected);
    (void)fflush(stderr);
    (void)dup2(real, STDERR_FILENO);
    (void)close(real);
    FILE *file = fopen(path, "rb");
    const size_t length = file != NULL ? fread(told, 1, size - 1, file) : 0;
    told[length] = '\0';
    if (file != NULL) {
        (void)fclose(file);
    }
    return is;
}

static size_t times(const char *text, const char *part) {
    size_t count = 0;
    for (const char *it = text; (it = strstr(it, part)) != NULL; it++) {
        count++;
    }
    return count;
}

/* `sun` is gone from the palette, which the game uses in two places. Each has an error, and the old
   code goes on, until the game is `mended`. */
static void check_a_name_that_is_gone(const char *palette, const char *mended, const char *shows) {
    static char told[8192];
    ludo_arena kept = {0};
    runner *r = play_three_slots(&kept);
    LUDO_CHECK(goes_on_to_print(r, "starts " ON_THE_SCREEN));
    const float x = host.rect.position.x;
    save("palette.ludo", palette);
    LUDO_CHECK(goes_on_quietly_to_print(r, "starts " ON_THE_SCREEN, told, sizeof told));
    LUDO_CHECK(run_status(r) == 0 && host.rect.position.x >= x + 29);
    LUDO_CHECK(strncmp(host.overlay, "main.ludo:15\n", 13) == 0);
    LUDO_CHECK(strstr(host.overlay, "sun") != NULL);
    if (times(told, "\n") != 2 || times(told, "main.ludo") < 2 || times(told, "sun") < 2) {
        (void)fprintf(stderr, "told:\n%s", told);
        LUDO_CHECK(!"each place has an error");
    }
    save("main.ludo", mended);
    LUDO_CHECK(goes_on_to_print(r, shows));
    LUDO_CHECK(host.overlay[0] == '\0' && host.rect.position.x >= x + 59);
    LUDO_CHECK(run_close(r) == 0);
    ludo_arena_destroy(&kept);
}

/* ---- An animation file that changes ------------------------------------------------------ */

#define CAT_FILE(numbers, animations, frames)                                                      \
    "use \"anim\"\n" numbers "pub const ANIMATIONS: " animations "pub const FRAMES: " frames

#define WALK_AND_BONK                                                                              \
    CAT_FILE(                                                                                      \
        "pub const WALK: usize = 0\npub const BONK: usize = 1\n",                                  \
        "[2]anim.Animation = {\n  { name = \"walk\", first = 0, count = 2 },\n"                    \
        "  { name = \"bonk\", first = 2, count = 1 },\n}\n",                                       \
        "[3]anim.AnimationFrame = {\n  { sprite = 1, ms = 2900 }, { sprite = 2, ms = 9000 },\n"    \
        "  { sprite = 7, ms = 300 },\n}\n")

/* One more before the two. */
#define IDLE_ADDED                                                                                 \
    CAT_FILE("pub const IDLE: usize = 0\npub const WALK: usize = 1\npub const BONK: usize = 2\n",  \
             "[3]anim.Animation = {\n  { name = \"idle\", first = 0, count = 1 },\n"               \
             "  { name = \"walk\", first = 1, count = 2 },\n"                                      \
             "  { name = \"bonk\", first = 3, count = 1 },\n}\n",                                  \
             "[4]anim.AnimationFrame = {\n  { sprite = 5, ms = 300 },\n"                           \
             "  { sprite = 1, ms = 2900 }, { sprite = 2, ms = 9000 },\n"                           \
             "  { sprite = 7, ms = 300 },\n}\n")

/* The walk is the last one, with another sprite. */
#define WALK_MOVED                                                                                 \
    CAT_FILE("pub const BONK: usize = 0\npub const WALK: usize = 1\n",                             \
             "[2]anim.Animation = {\n  { name = \"bonk\", first = 0, count = 1 },\n"               \
             "  { name = \"walk\", first = 1, count = 2 },\n}\n",                                  \
             "[3]anim.AnimationFrame = {\n  { sprite = 7, ms = 300 },\n"                           \
             "  { sprite = 3, ms = 2900 }, { sprite = 2, ms = 9000 },\n}\n")

#define BONK_DELETED                                                                               \
    CAT_FILE(                                                                                      \
        "pub const WALK: usize = 0\n",                                                             \
        "[1]anim.Animation = {\n  { name = \"walk\", first = 0, count = 2 },\n}\n",                \
        "[2]anim.AnimationFrame = {\n  { sprite = 1, ms = 2900 }, { sprite = 2, ms = 9000 },\n"    \
        "}\n")

#define WALK_RENAMED                                                                               \
    CAT_FILE(                                                                                      \
        "pub const TROT: usize = 0\n",                                                             \
        "[1]anim.Animation = {\n  { name = \"trot\", first = 0, count = 2 },\n}\n",                \
        "[2]anim.AnimationFrame = {\n  { sprite = 1, ms = 2900 }, { sprite = 2, ms = 9000 },\n"    \
        "}\n")

/* It prints each new sprite, and each time that the animation starts. */
#define ANIMATED_GAME(walk)                                                                        \
    "use \"anim\"\nuse \"./cat.ludo\"\n"                                                           \
    "persist player: !anim.Player = {}\npersist seen: !usize = 0\npersist before: !f64 = 9.0\n"    \
    "frame(screen: !Target, scratch: !Scratch)\n"                                                  \
    "  player!.play(cat.ANIMATIONS, cat." walk ")\n"                                               \
    "  player!.update(cat.ANIMATIONS, cat.FRAMES, 1.0 / 60.0)\n"                                   \
    "  $.print(\"starts\") if player.t < before\n  before! = player.t\n"                           \
    "  now := player.sprite(cat.ANIMATIONS, cat.FRAMES) or 0\n"                                    \
    "  text: ![64]u8 = { [_] = 0 }\n"                                                              \
    "  $.print(format(text!, \"{}\", now)) if now != seen\n  seen! = now\nend\n"

/* Each save takes half a second, and the walk shows its first sprite until the sixth. */
static void check_an_animation_goes_on_when_its_file_changes(void) {
    ludo_arena kept = {0};
    save("cat.ludo", WALK_AND_BONK);
    save("main.ludo", ANIMATED_GAME("WALK"));
    host = (ludo_platform){.now = 5 * SECOND, .shortest = UINT64_MAX, .has_slots = true};
    host.stub.memory = &kept;
    runner *r = run_open(at("main.ludo"), NULL, 0, RUN_FILES_BY_PATH, &compiled);
    LUDO_CHECK(goes_on_to_print(r, "starts 1 "));
    save("cat.ludo", IDLE_ADDED);
    LUDO_CHECK(goes_on_to_print(r, "starts 1 "));
    save("cat.ludo", WALK_MOVED);
    LUDO_CHECK(goes_on_to_print(r, "starts 1 3 "));
    save("cat.ludo", BONK_DELETED);
    LUDO_CHECK(goes_on_to_print(r, "starts 1 3 1 "));
    LUDO_CHECK(host.overlay[0] == '\0');

    /* The name that the code has is gone: an error, and the old code plays on to its next sprite.
     */
    save("cat.ludo", WALK_RENAMED);
    static char told[8192];
    LUDO_CHECK(goes_on_quietly_to_print(r, "starts 1 3 1 ", told, sizeof told));
    LUDO_CHECK(strncmp(host.overlay, "main.ludo:7\n", 12) == 0 && strstr(host.overlay, "WALK"));
    LUDO_CHECK(goes_on_to_print(r, "starts 1 3 1 2 "));
    save("main.ludo", ANIMATED_GAME("TROT"));
    LUDO_CHECK(goes_on_to_print(r, "starts 1 3 1 2 starts 1 "));
    LUDO_CHECK(run_status(r) == 0 && host.overlay[0] == '\0');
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
    check_a_moved_slot_changes_nothing_on_the_screen();
    check_a_name_that_is_gone(SUN_RENAMED, GAME("glow"), "starts " ON_THE_SCREEN "starts ");
    check_a_name_that_is_gone(SUN_DELETED, GAME("moon"),
                              "starts " ON_THE_SCREEN "starts 2: 12764103 ");
    check_an_animation_goes_on_when_its_file_changes();
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
