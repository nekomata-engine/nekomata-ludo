/* The library's own test programs, played interpreted and compiled over ludo's made-up host, which
   must do the same (compare.h in ludo's src/driver/tests/). `make check` puts them beside a copy of
   libs/ in the folder that this is given. */
#include "compare.h"
#include "ludo_compiler.h"
#include "test.h"

#include <string.h>

static void check_plays(const char *path, const play *how) {
    subject program;
    LUDO_CHECK(subject_open(&program, path));
    LUDO_CHECK(program.checked != NULL && plays_the_same(&program, &interpreter, &compiled, how));
    subject_close(&program);
}

/* ---- What it draws ----------------------------------------------------------------------- */

/* The picture that a game of even pixels draws into, and the screen that it is then put on, all
   over it. */
#define ON_PAGE "target=1073741824\t"
#define ON_SCREEN "target=3\t"
#define PAGE_ON_THE_SCREEN                                                                         \
    "fill_sprite\t" ON_SCREEN "image=1073741824\tposition.x=640 (0x44200000)\tposition.y=360 "     \
    "(0x43b40000)\tsize.x=1280 (0x44a00000)\tsize.y=720 (0x44340000)"

/* A box over the whole canvas, up to how red it is. */
#define OVER_THE_CANVAS(on)                                                                        \
    "fill_rect\t" on "position.x=0 (0x00000000)\tposition.y=0 (0x00000000)\tsize.x=1280 "          \
    "(0x44a00000)\tsize.y=720 (0x44340000)\tpaint.r="

/* The colour of the test program's flash, up to how much of it there is. */
#define RED_OVER_THE_CANVAS(on) OVER_THE_CANVAS(on) "255\tpaint.g=0\tpaint.b=77\tpaint.a="

/* A text of 6 pixels on a canvas four times as large, by its place there. */
#define WRITE(text, x, y)                                                                          \
    "text='" text "'\tfont=1\tfont_size=24 (0x41c00000)\tposition.x=" x "\tposition.y=" y

/* A rectangle by its place and size on the canvas. */
#define PUT(x, y, w, h) "position.x=" x "\tposition.y=" y "\tsize.x=" w "\tsize.y=" h

/* Its own asserts hold, and it puts these on the canvas. */
static void check_the_promises(const char *folder) {
    static const char *const shows[] = {
        "frame 1, print\tline='the library keeps its promises'",
        /* The first and the last sprite of a sheet of 16 by 16, in cells of 8 by 4. */
        "position.x=0 (0x00000000)\tposition.y=0 (0x00000000)\tsize.x=8 (0x41000000)\t"
        "size.y=4 (0x40800000)",
        "position.x=8 (0x41000000)\tposition.y=12 (0x41400000)\tsize.x=8 (0x41000000)\t"
        "size.y=4 (0x40800000)",
        /* A key: its side, its top and its shine. */
        PUT("40 (0x42200000)", "172 (0x432c0000)", "44 (0x42300000)",
            "44 (0x42300000)") "\tpaint.r=51\tpaint.g=0\tpaint.b=0",
        PUT("40 (0x42200000)", "168 (0x43280000)", "44 (0x42300000)",
            "40 (0x42200000)") "\tpaint.r=0\tpaint.g=51\tpaint.b=0",
        PUT("44 (0x42300000)", "164 (0x43240000)", "36 (0x42100000)",
            "4 (0x40800000)") "\tpaint.r=0\tpaint.g=0\tpaint.b=51",
        /* The heads of the arrows: up, down, left and right. */
        PUT("56 (0x42600000)", "260 (0x43820000)", "12 (0x41400000)", "4 (0x40800000)"),
        PUT("52 (0x42500000)", "264 (0x43840000)", "20 (0x41a00000)", "4 (0x40800000)"),
        PUT("108 (0x42d80000)", "268 (0x43860000)", "12 (0x41400000)", "4 (0x40800000)"),
        PUT("104 (0x42d00000)", "264 (0x43840000)", "20 (0x41a00000)", "4 (0x40800000)"),
        PUT("56 (0x42600000)", "340 (0x43aa0000)", "4 (0x40800000)", "12 (0x41400000)"),
        PUT("60 (0x42700000)", "336 (0x43a80000)", "4 (0x40800000)", "20 (0x41a00000)"),
        PUT("116 (0x42e80000)", "340 (0x43aa0000)", "4 (0x40800000)", "12 (0x41400000)"),
        PUT("112 (0x42e00000)", "336 (0x43a80000)", "4 (0x40800000)", "20 (0x41a00000)"),
        /* Words alone, the button and the key of two controls, and words after a key. */
        WRITE("words", "40 (0x42200000)", "106 (0x42d40000)"),
        WRITE("A", "52 (0x42500000)", "186 (0x433a0000)"),
        WRITE("C", "52 (0x42500000)", "426 (0x43d50000)"),
        WRITE("cheat", "104 (0x42d00000)", "426 (0x43d50000)"),
        /* A flash as it begins, halfway, and there in another colour. */
        RED_OVER_THE_CANVAS(ON_SCREEN) "255",
        RED_OVER_THE_CANVAS(ON_SCREEN) "128",
        OVER_THE_CANVAS(ON_SCREEN) "255\tpaint.g=255\tpaint.b=255\tpaint.a=128",
        OVER_THE_CANVAS(ON_SCREEN) "255\tpaint.g=255\tpaint.b=255\tpaint.a=50",
        /* The pause menu: its veil and its box, its head, the light and the words of the
           row it is at, and a volume of 3, the third step of it and the fourth. */
        OVER_THE_CANVAS(ON_SCREEN) "0\tpaint.g=0\tpaint.b=0\tpaint.a=140",
        PUT("136 (0x43080000)", "96 (0x42c00000)", "1008 (0x447c0000)",
            "528 (0x44040000)") "\tpaint.r=0\tpaint.g=51\tpaint.b=51",
        "text='PAUSED'\tfont=1\tfont_size=48 (0x42400000)\tposition.x=496 "
        "(0x43f80000)\tposition.y=180 (0x43340000)",
        PUT("160 (0x43200000)", "320 (0x43a00000)", "960 (0x44700000)", "60 (0x42700000)"),
        WRITE("Sound effects", "224 (0x43600000)", "350 (0x43af0000)"),
        PUT("800 (0x44480000)", "336 (0x43a80000)", "20 (0x41a00000)",
            "28 (0x41e00000)") "\tpaint.r=51\tpaint.g=0\tpaint.b=51",
        PUT("824 (0x444e0000)", "356 (0x43b20000)", "20 (0x41a00000)", "8 (0x41000000)"),
        /* Its question. */
        "text='CLEAR SAVED DATA?'\tfont=1\tfont_size=48 (0x42400000)\tposition.x=232 "
        "(0x43680000)\tposition.y=152 (0x43180000)",
        WRITE("The best run is lost.", "388 (0x43c20000)", "238 (0x436e0000)"),
        WRITE("No, keep it", "224 (0x43600000)", "438 (0x43db0000)"),
        /* With seven rows: the last of its own, and a button. */
        WRITE("Quit", "224 (0x43600000)", "498 (0x43f90000)"),
        WRITE("B", "850 (0x44548000)", "662 (0x44258000)"),
        /* A game of even pixels: the flash and the menu are in its picture, once each,
           and that is put on the screen last. */
        RED_OVER_THE_CANVAS(ON_PAGE) "255",
        OVER_THE_CANVAS(ON_PAGE) "0\tpaint.g=0\tpaint.b=0\tpaint.a=140",
        "fill_text\t" ON_PAGE "text='PAUSED'",
        "frame 1, " PAGE_ON_THE_SCREEN,
    };
    const play how = {.frames = 1,
                      .shows = shows,
                      .show_count = sizeof shows / sizeof shows[0],
                      .on_canvas = true};
    char path[512];
    (void)snprintf(path, sizeof path, "%s/nekomata.ludo", folder);
    check_plays(path, &how);
}

/* What nekomata's own tests ask of `anim`. */
static void check_anim_keeps_its_promises(const char *folder) {
    static const char *const shows[] = {"print\tline='anim keeps its promises'"};
    static const play how = {.shows = shows, .show_count = 1};
    char path[512];
    (void)snprintf(path, sizeof path, "%s/anim.ludo", folder);
    check_plays(path, &how);
}

/* The two sprites of the example, cut out of its sheet. */
#define SPRITE_1 "2147483648"
#define SPRITE_2 "2147483649"
#define AT_CENTRE(x) "\tposition.x=" x "\tposition.y=68 (0x42880000)"

/* The example: the cat idles for a second and a half, walks for a second, bonks on the way, then
   stands. It idles for 1.2 s on its first sprite, and takes a step every 0.3 s. nekomata's own
   example does the same in each of these frames. */
static void check_the_example(const char *folder) {
    static const ludo_key d[] = {LUDO_KEY_D}, a[] = {LUDO_KEY_A},
                          d_and_j[] = {LUDO_KEY_D, LUDO_KEY_J}, w[] = {LUDO_KEY_W},
                          s[] = {LUDO_KEY_S};
    static const held script[] = {
        {.frames = 90},
        {.frames = 60, .keys = d, .key_count = 1},
        {.frames = 1, .keys = d_and_j, .key_count = 2},
        {.frames = 49, .keys = d, .key_count = 1},
        {.frames = 1, .keys = w, .key_count = 1},
        {.frames = 30, .keys = a, .key_count = 1},
        {.frames = 1, .keys = s, .key_count = 1},
    };
    static const char *const shows[] = {
        /* Its second sprite after 1.2 s, which is 72 frames. */
        "frame 71, fill_sprite\t" ON_PAGE "image=" SPRITE_1 AT_CENTRE("80 (0x42a00000)"),
        "frame 72, fill_sprite\t" ON_PAGE "image=" SPRITE_2 AT_CENTRE("80 (0x42a00000)"),
        "frame 90, fill_text\t" ON_PAGE "text='idle x1.0'",
        /* The first step puffs at once. */
        "frame 91, stroke_ellipse\t",
        "frame 91, fill_text\t" ON_PAGE "text='walk x1.0'",
        "frame 150, fill_sprite\t" ON_PAGE "image=" SPRITE_1 AT_CENTRE("120 (0x42f00000)"),
        /* It bonks where it stands, and for 560 ms though D is held. */
        "frame 151, fill_text\t" ON_PAGE "text='bonk x1.0'",
        "frame 184, fill_sprite\t" ON_PAGE "image=" SPRITE_2 AT_CENTRE("120 (0x42f00000)"),
        "frame 200, fill_text\t" ON_PAGE "text='walk x1.0'",
        "frame 201, fill_text\t" ON_PAGE "text='idle x2.0'",
        "frame 231, fill_text\t" ON_PAGE "text='walk x2.0'",
        "frame 232, fill_text\t" ON_PAGE "text='idle x1.0'",
    };
    const play how = {.frames = 240,
                      .script = script,
                      .script_count = sizeof script / sizeof script[0],
                      .shows = shows,
                      .show_count = sizeof shows / sizeof shows[0]};
    char path[512];
    (void)snprintf(path, sizeof path, "%s/examples/animation/animation.ludo", folder);
    check_plays(path, &how);
}

/* ---- What stops with a message ----------------------------------------------------------- */

static void check_a_full_save_names_the_entry(const char *folder) {
    static const char *const shows[] = {
        "nekomata.put_entry: there is no entry 13, as the save has room for 13 from 0"};
    static const play how = {.shows = shows, .show_count = 1, .fault = "assert"};
    char path[512];
    (void)snprintf(path, sizeof path, "%s/nekomata_full_save.ludo", folder);
    check_plays(path, &how);
}

typedef struct mistake {
    const char *entry;
    const char *want; /* as the record has it, where a quote has a backslash */
    bool panics;      /* and is not stopped by an assert */
} mistake;

#define WITH_ENGINE "use \"nekomata\"\n"

/* A sheet of 18 by 19 has 8 cells of 8 by 4, and what is left over is none. */
#define WITH_SHEET                                                                                 \
    WITH_ENGINE "picture := $.graphics.slice_image($.graphics.debug_image, { "                     \
                "position = $.vec2(0.0, 0.0), size = $.vec2(18.0, 19.0) })\n"                      \
                "sheet: nekomata.Sheet = { image = picture, cell = $.vec2(8.0, 4.0) }\n"

/* Two animations that can be played, two that cannot, and two of one name. */
#define WITH_ANIM                                                                                  \
    "use \"anim\"\n"                                                                               \
    "const A: [6]anim.Animation = {\n"                                                             \
    "  { name = \"walk\", first = 0, count = 2 }, "                                                \
    "{ name = \"hit\", mode = anim.Mode.once, first = 1, count = 1 },\n"                           \
    "  { name = \"long\", first = 1, count = 3 }, { name = \"still\", first = 2, count = 1 },\n"   \
    "  { name = \"twin\", first = 0, count = 1 }, { name = \"twin\", first = 1, count = 1 },\n}\n" \
    "const F: [3]anim.AnimationFrame = {\n"                                                        \
    "  { sprite = 1, ms = 125, event = \"step\" }, { sprite = 2, ms = 125 }, "                     \
    "{ sprite = 3, ms = 0 },\n}\n"                                                                 \
    "zero: f64 = 0.0\n"
#define WITH_PLAYER WITH_ANIM "p: !anim.Player = {}\n"

static void check_the_mistakes(const char *folder) {
    static const mistake mistakes[] = {
        {WITH_ENGINE "_ = nekomata.start({ size = $.vec2(320.0, 200.0) })\n",
         "nekomata.start: the size is not 16 by 9", false},
        {WITH_ENGINE "_ = nekomata.start({ size = $.vec2(0.0, 0.0) })\n",
         "nekomata.start: the size is not 16 by 9", false},
        {WITH_ENGINE "_ = nekomata.zoom_of($.vec2(270.0, 480.0))\n",
         "nekomata.zoom_of: the size is not 16 by 9", false},
        {WITH_ENGINE "s: !nekomata.Shake = {}\ns!.screen_shake(0.0, 4.0)\n",
         "nekomata.screen_shake: it lasts no time", false},
        {WITH_ENGINE "s: !nekomata.Shake = {}\ns!.screen_shake(0.5, -4.0)\n",
         "nekomata.screen_shake: the pixels are below zero", false},
        {WITH_ENGINE "n: !nekomata.Engine = nekomata.start({ size = $.vec2(320.0, 180.0) })\n"
                     "n!.flash(0.0, $.rgb8(255, 0, 77))\n",
         "nekomata.flash: it lasts no time", false},
        {WITH_ENGINE "p: !nekomata.Players = {}\np!.hand_out(p.pads, false, { 1, 1 })\n",
         "nekomata.hand_out: the order does not name each player once", false},
        {WITH_ENGINE "p: !nekomata.Players = {}\np!.hand_out(p.pads, false, { 1, 2 })\n",
         "nekomata.hand_out: the order does not name each player once", false},
        {WITH_ENGINE "p: nekomata.Players = {}\n_ = p.playing(2, true)\n",
         "nekomata.playing: there is no such player", false},
        {WITH_ENGINE "n: !nekomata.Engine = nekomata.start({ size = $.vec2(320.0, 180.0) })\n"
                     "_ = n!.let_through(2, true)\n",
         "nekomata.let_through: there is no such player", false},
        {WITH_ENGINE "v: nekomata.Volumes = {}\n_ = v.loudness(11)\n",
         "nekomata.loudness: the volume is above full", false},
        {WITH_ENGINE "_ = nekomata.key(\"A\").one_of(1)\n", "nekomata.one_of: there is no such key",
         false},
        {WITH_ENGINE "_ = nekomata.sprite({ image = $.graphics.debug_image, "
                     "cell = $.vec2(8.0, 0.0) }, 1)\n",
         "nekomata.sprite: a cell has no size", false},
        {WITH_ENGINE "bytes: ![26]u8 = { [_] = 0 }\nnekomata.put_entry(bytes!, 2, 7, 3)\n",
         "nekomata.put_entry: there is no entry 2, as the save has room for 2 from 0", false},
        {WITH_SHEET "_ = nekomata.sprite(sheet, 9)\n",
         "nekomata.sprite: there is no sprite 9, only 1 to 8", true},
        {WITH_SHEET "_ = nekomata.sprite(sheet, 0)\n",
         "nekomata.sprite: there is no sprite 0, only 1 to 8", true},
        {WITH_ENGINE "_ = nekomata.colour({ name = \"sky\", colour = 0xff1d2b53 })\n",
         "nekomata.colour: \\\"sky\\\" has more than the six digits of a colour", true},
        {WITH_ENGINE "slots: [1]nekomata.PaletteSlot = "
                     "{ { name = \"sky\", painted = 0xff1d2b53, colour = 0x1d2b53 } }\n"
                     "_ = nekomata.recoloured($.graphics.debug_image, slots)\n",
         "nekomata.recoloured: \\\"sky\\\" has more than the six digits of a colour", true},
        {WITH_ENGINE "slots: [257]nekomata.PaletteSlot = "
                     "{ [_] = { name = \"sky\", colour = 0x1d2b53 } }\n"
                     "_ = nekomata.recoloured($.graphics.debug_image, slots)\n",
         "nekomata.recoloured: a palette has 256 slots at most", false},
        {WITH_ENGINE "r: !nekomata.Recoloured = nekomata.recoloured($.graphics.debug_image, {})\n"
                     "slots: [1]nekomata.PaletteSlot = "
                     "{ { name = \"sky\", painted = 1, colour = 0xff1d2b53 } }\n"
                     "r!.follow($.graphics.debug_image, slots)\n",
         "nekomata.follow: \\\"sky\\\" has more than the six digits of a colour", true},
        {WITH_ANIM "_ = anim.sprite_at(A, F, 6, 0.0)\n",
         "anim.sprite_at: there is no animation 6, as there are 6 from 0", true},
        {WITH_ANIM "_ = anim.sprite_at(A, F, 2, 0.0)\n",
         "anim.sprite_at: \\\"long\\\" has 3 animation frames from 1, and the list has only 3",
         true},
        {WITH_ANIM "_ = anim.sprite_at(A, F, 3, 0.0)\n",
         "anim.sprite_at: animation frame 0 of \\\"still\\\" lasts no time", true},
        {WITH_ANIM "_ = anim.sprite_at(A, F, 0, zero / zero)\n",
         "anim.sprite_at: the time is nan, which is no finite number", true},
        {WITH_ANIM "_ = anim.frame_at(A, F, 0, 1.0 / zero)\n",
         "anim.frame_at: the time is inf, which is no finite number", true},
        {WITH_ANIM "_ = anim.round_ms(A, F, 0, -1.0 / zero)\n",
         "anim.round_ms: the time is -inf, which is no finite number", true},
        {WITH_ANIM "_ = anim.events_between(A, F, 0, \"step\", zero / zero, 1.0)\n",
         "anim.events_between: the time is nan, which is no finite number", true},
        {WITH_ANIM "_ = anim.events_between(A, F, 0, \"step\", 0.0, 1.0 / zero)\n",
         "anim.events_between: the time is inf, which is no finite number", true},
        {WITH_ANIM "_ = anim.events_between(A, F, 0, \"step\", 0.0, 2500.5)\n",
         "anim.events_between: the time has more than 10000 rounds of \\\"walk\\\"", true},
        {WITH_ANIM "_ = anim.starts_between(A, F, 1, 0, 0.0, 1.0)\n",
         "anim.starts_between: \\\"hit\\\" has no animation frame at 0", true},
        {WITH_ANIM "_ = anim.starts_between(A, F, 1, 2, 0.0, 1.0)\n",
         "anim.starts_between: \\\"hit\\\" has no animation frame at 2", true},
        {WITH_ANIM "_ = anim.starts_between(A, F, 0, 0, zero / zero, 1.0)\n",
         "anim.starts_between: the time is nan, which is no finite number", true},
        {WITH_ANIM "_ = anim.starts_between(A, F, 0, 0, 0.0, 1.0 / zero)\n",
         "anim.starts_between: the time is inf, which is no finite number", true},
        {WITH_PLAYER "p!.play(A, 6)\n", "anim.play: there is no animation 6, as there are 6 from 0",
         true},
        {WITH_PLAYER "p!.restart(A, 7)\n",
         "anim.restart: there is no animation 7, as there are 6 from 0", true},
        {WITH_PLAYER "p!.play(A, 5)\n", "anim.play: two animations are called \\\"twin\\\"", true},
        {WITH_PLAYER "p!.play(A, 2)\n"
                     "p!.update(A, F, 0.1)\n",
         "anim.update: \\\"long\\\" has 3 animation frames from 1, and the list has only 3", true},
        {WITH_PLAYER "p!.play(A, 0)\n"
                     "p!.update(A, F, zero / zero)\n",
         "anim.update: the time is nan, which is no finite number", true},
        {WITH_PLAYER "p!.play(A, 0)\n"
                     "p!.update(A, F, 1e9)\n",
         "anim.update: the time has more than 10000 rounds of \\\"walk\\\"", true},
        {WITH_PLAYER "p!.play(A, 3)\n"
                     "_ = p.sprite(A, F)\n",
         "anim.sprite: animation frame 0 of \\\"still\\\" lasts no time", true},
        {WITH_PLAYER "_ = p.done(A, F, 6)\n",
         "anim.done: there is no animation 6, as there are 6 from 0", true},
        {WITH_PLAYER "_ = p.playing(A, F, 6)\n",
         "anim.playing: there is no animation 6, as there are 6 from 0", true},
        {WITH_PLAYER "p!.name = \"run\"\n"
                     "p!.update(A, F, 0.1)\n",
         "anim.update: it plays \\\"run\\\", and there is no such animation any more", true},
        {WITH_PLAYER
         "a: [1]anim.Animation = { { name = \"all\", first = 0, count = 17 } }\n"
         "f: ![17]anim.AnimationFrame = { [_] = { sprite = 1, ms = 1 } }\n"
         "names: [17]string = { \"a\", \"b\", \"c\", \"d\", \"e\", \"f\", \"g\", \"h\", \"i\", "
         "\"j\", \"k\", \"l\", \"m\", \"n\", \"o\", \"p\", \"q\" }\n"
         "for i in 0..<names.len do f![i].event = names[i] end\n"
         "p!.play(a, 0)\np!.update(a, f, 0.016)\n$.print(\"sixteen\")\n"
         "p!.update(a, f, 0.017)\n",
         "anim.update: it passes more than 16 different animation events", true},
    };
    char path[512];
    (void)snprintf(path, sizeof path, "%s/mistake.ludo", folder);
    for (size_t i = 0; i < sizeof mistakes / sizeof mistakes[0]; i++) {
        FILE *file = fopen(path, "wb");
        LUDO_CHECK(file != NULL && fputs(mistakes[i].entry, file) >= 0);
        LUDO_CHECK(file != NULL && fclose(file) == 0);
        const play how = {.shows = &mistakes[i].want,
                          .show_count = 1,
                          .fault = mistakes[i].panics ? "panic" : "assert"};
        check_plays(path, &how);
    }
}

int main(int argc, char **argv) {
    if (argc != 2 || !ludo_compiler_runs_here()) {
        (void)fputs("usage: play_library FOLDER, on Linux on x86-64\n", stderr);
        return 2;
    }
    check_the_promises(argv[1]);
    check_anim_keeps_its_promises(argv[1]);
    check_the_example(argv[1]);
    check_a_full_save_names_the_entry(argv[1]);
    check_the_mistakes(argv[1]);
    if (ludo_test_failures != 0) {
        (void)fprintf(stderr, "%d check(s) failed\n", ludo_test_failures);
        return 1;
    }
    (void)puts("ok");
    return 0;
}
