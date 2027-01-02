#include "tools_play.h"

#include "ludo_compiler.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { PATH = 4096, LINE = 512, LINES = 256 };

left left_behind;
unsigned reads_fail_from;
static unsigned frame_now; /* the first is 1 */
static const char *played_from;

const ludo_key enter[1] = {LUDO_KEY_ENTER};
const ludo_key undo[2] = {LUDO_KEY_LEFT_CONTROL, LUDO_KEY_Z};

/* ---- A program of tests --------------------------------------------------------------- */

bool tools_begin(int argc, char **argv) {
    if (argc != 2 || !ludo_compiler_runs_here()) {
        (void)fputs("usage: play_tools FOLDER, on Linux on x86-64\n", stderr);
        return false;
    }
    played_from = argv[1];
    return true;
}

static void path_of(char *out, const char *file) {
    (void)snprintf(out, PATH, "%s/%s", played_from, file);
}

static void give_up(const char *why) {
    (void)fprintf(stderr, "%s\n", why);
    exit(1);
}

enum { LONGEST_TEXT = 8192 };

/* Reads the file once. */
static const char *text_of(char text[LONGEST_TEXT], const char *file) {
    char path[PATH];
    if (text[0] == '\0') {
        path_of(path, file);
        FILE *it = fopen(path, "rb");
        if (it == NULL || fread(text, 1, LONGEST_TEXT - 1, it) == 0) {
            (void)fprintf(stderr, "cannot read %s\n", path);
        }
        if (it != NULL) {
            (void)fclose(it);
        }
    }
    return text;
}

static const char *text_with(char out[LONGEST_TEXT], const char *text, const char *from,
                             const char *to) {
    const char *at = strstr(text, from);
    if (at == NULL) {
        give_up("the file that the tests change does not have that part");
        return out;
    }
    (void)snprintf(out, LONGEST_TEXT, "%.*s%s%s", (int)(at - text), text, to, at + strlen(from));
    return out;
}

const char *rooftops(void) {
    static char text[LONGEST_TEXT];
    return text_of(text, "rooftops_palette.ludo");
}

const char *rooftops_with(const char *from, const char *to) {
    static char text[LONGEST_TEXT];
    return text_with(text, rooftops(), from, to);
}

const char *cat(void) {
    static char text[LONGEST_TEXT];
    return text_of(text, "examples/animation/animations/cat.ludo");
}

const char *cat_with(const char *from, const char *to) {
    static char text[LONGEST_TEXT];
    return text_with(text, cat(), from, to);
}

/* ---- Engines that tell what the folder has at the end --------------------------------- */

static const ludo_host *stub;
static ludo_host ours;

/* Whether `ludo check` takes this text as a file of the folder that is played. */
static bool is_taken_as(const char *file, const char *text) {
    char path[PATH];
    subject program;
    path_of(path, file);
    FILE *it = fopen(path, "wb");
    if (it == NULL) {
        return false;
    }
    const bool wrote = fputs(text, it) >= 0;
    if (fclose(it) != 0 || !wrote) {
        return false;
    }
    const bool good = subject_open(&program, path) && program.checked != NULL;
    subject_close(&program);
    return good;
}

bool is_taken_by_ludo(const char *text) { return is_taken_as("palette.ludo", text); }

static void keep_animation(const uint8_t *bytes, size_t length) {
    static char taken[sizeof left_behind.animation]; /* so that one text is asked for once */
    if (length >= sizeof taken) {
        give_up("the tools wrote an animation file that is too long for the tests");
        return;
    }
    memcpy(left_behind.animation, bytes, length);
    left_behind.animation[length] = '\0';
    if (strcmp(taken, left_behind.animation) != 0) {
        if (!is_taken_as("written_animation.ludo", left_behind.animation)) {
            (void)fputs(left_behind.animation, stderr);
            give_up("ludo does not take the animation file that the tools wrote");
        }
        memcpy(taken, left_behind.animation, length + 1);
    }
}

static ludo_file_status write_file(void *context, ludo_folder_id id, const uint8_t *path,
                                   size_t path_length, const uint8_t *bytes, size_t length) {
    static const char folder[] = "animations/";
    left_behind.writes++;
    const ludo_file_status status = stub->write_file(context, id, path, path_length, bytes, length);
    if (status == LUDO_FILE_OK && path_length > sizeof folder - 1 &&
        memcmp(path, folder, sizeof folder - 1) == 0) {
        keep_animation(bytes, length);
    }
    return status;
}

static ludo_file_status read_folder_file(void *context, ludo_folder_id id, const uint8_t *path,
                                         size_t path_length, const uint8_t **bytes,
                                         size_t *length) {
    return reads_fail_from != 0 && frame_now >= reads_fail_from
               ? LUDO_FILE_FAILED
               : stub->read_file(context, id, path, path_length, bytes, length);
}

/* ---- Pictures in letters ---------------------------------------------------------------- */

static uint32_t pixel_of(uint8_t letter) {
    static const struct {
        char letter;
        uint32_t pixel;
    } pixels[] = {{'b', 0xff1d2b53}, {'r', 0xffff004d}, {'p', 0xffff77a8}, {'h', 0xffffccaa},
                  {'x', 0xff00aa33}, {'R', 0x80ff004d}, {'s', 0x00ff004d}};
    for (size_t i = 0; i < COUNT(pixels); i++) {
        if ((uint8_t)pixels[i].letter == letter) {
            return pixels[i].pixel;
        }
    }
    return 0;
}

static ludo_decode_status decode_shades(void *context, ludo_image_id image, const uint8_t *digits,
                                        size_t length) {
    size_t wide = 0;
    for (size_t i = 0; i < length; i++) {
        wide = wide * 10 + (size_t)(digits[i] - '0');
    }
    if (stub->resize_image(context, image, (int32_t)wide, (int32_t)wide) != LUDO_RESIZED) {
        return LUDO_DECODE_NO_MEMORY;
    }
    uint32_t *pixels = stub->get_pixels(context, image);
    for (size_t i = 0; i < wide * wide; i++) {
        const size_t shade = i % wide;
        pixels[i] = i / wide <= shade ? 0xff400000u + (uint32_t)shade : 0;
    }
    return LUDO_DECODE_OK;
}

static ludo_decode_status decode_all_unlike(void *context, ludo_image_id image) {
    enum { WIDE = 60 };
    if (stub->resize_image(context, image, WIDE, WIDE) != LUDO_RESIZED) {
        return LUDO_DECODE_NO_MEMORY;
    }
    uint32_t *pixels = stub->get_pixels(context, image);
    for (uint32_t i = 0; i < WIDE * WIDE; i++) {
        pixels[i] = 0xff800000u + i;
    }
    return LUDO_DECODE_OK;
}

static ludo_decode_status decode_image(void *context, ludo_image_id image, const uint8_t *bytes,
                                       size_t length) {
    const size_t head = sizeof PICTURE - 1;
    const size_t shades = sizeof SHADES - 1;
    if (length > shades && memcmp(bytes, SHADES, shades) == 0) {
        return decode_shades(context, image, bytes + shades, length - shades);
    }
    if (length == sizeof ALL_UNLIKE - 1 && memcmp(bytes, ALL_UNLIKE, length) == 0) {
        return decode_all_unlike(context, image);
    }
    if (length <= head || memcmp(bytes, PICTURE, head) != 0) {
        return stub->decode_image(context, image, bytes, length);
    }
    bytes += head;
    length -= head;
    const uint8_t *end = memchr(bytes, '\n', length);
    const size_t width = end != NULL ? (size_t)(end - bytes) : length;
    const size_t height = length / (width + 1);
    if (stub->resize_image(context, image, (int32_t)width, (int32_t)height) != LUDO_RESIZED) {
        return LUDO_DECODE_NO_MEMORY;
    }
    uint32_t *pixels = stub->get_pixels(context, image);
    for (size_t i = 0; i < width * height; i++) {
        pixels[i] = pixel_of(bytes[i / width * (width + 1) + i % width]);
    }
    return LUDO_DECODE_OK;
}

/* ---- What the frame shows --------------------------------------------------------------- */

enum { DRAWN = 4096, DRAWN_PIXELS = 1 << 18 };

/* The made-up host's numbers: of the canvas, and of the first image that a program draws into. */
enum { THE_CANVAS = 3 };
static const unsigned THE_DRAWER = 0x40000000;

typedef struct drawn {
    ludo_target_id on; /* the canvas, or the image that is drawn into */
    ludo_vec2 position;
    ludo_vec2 size;
    ludo_color colour;      /* of a box */
    const uint32_t *pixels; /* of a sprite, or NULL */
    ludo_target_id drawing; /* what the sprite shows, where the program drew that itself; or none */
    size_t width;
    size_t height;
} drawn;

/* Of the frame that is drawn now, and so of the last one at the end. */
static drawn drawn_now[DRAWN];
static size_t drawn_count;
static uint32_t drawn_pixels[DRAWN_PIXELS];
static size_t drawn_pixel_count;

static void forget_what_is_drawn(void) {
    drawn_count = 0;
    drawn_pixel_count = 0;
}

static void keep(drawn it) {
    if (drawn_count == DRAWN) {
        give_up("a frame draws too much for pixel_at");
    }
    drawn_now[drawn_count++] = it;
}

/* The drawing of each frame begins with a box over all of the canvas, and what a frame reads comes
   before that. */
static void fill_rect(void *context, ludo_target_id target, const ludo_rect_desc *desc) {
    const float whole = 1280;
    if (target == THE_CANVAS && desc->size.x >= whole) {
        forget_what_is_drawn();
        frame_now++;
    }
    keep((drawn){
        .on = target, .position = desc->position, .size = desc->size, .colour = desc->paint.color});
    stub->fill_rect(context, target, desc);
}

static void fill_sprite(void *context, ludo_target_id target, const ludo_sprite_desc *desc) {
    const ludo_vec2 size = stub->image_size(context, desc->image);
    uint32_t *pixels = drawn_pixels + drawn_pixel_count;
    const size_t count = (size_t)size.x * (size_t)size.y;
    if (count > DRAWN_PIXELS - drawn_pixel_count) {
        give_up("a frame's sprites have too many pixels for pixel_at");
    }
    if (stub->read_pixels(context, desc->image, pixels)) {
        drawn_pixel_count += count;
        keep((drawn){.on = target,
                     .position = desc->position,
                     .size = desc->size,
                     .pixels = pixels,
                     .width = (size_t)size.x,
                     .height = (size_t)size.y});
    } else if (desc->image == THE_DRAWER) {
        /* The made-up host's number of the image is that of the target too. */
        keep((drawn){
            .on = target, .position = desc->position, .size = desc->size, .drawing = desc->image});
    }
    stub->fill_sprite(context, target, desc);
}

static uint32_t over(uint32_t below, uint32_t pixel, unsigned shift) {
    const uint32_t alpha = pixel >> 24;
    const uint32_t a = below >> shift & 255;
    const uint32_t b = pixel >> shift & 255;
    return ((a * (255 - alpha) + b * alpha + 127) / 255) << shift;
}

/* A target's own picture, with what is see-through as black. Each image is as large as the sprite
   that shows it. */
static uint32_t pixel_on(ludo_target_id target, float x, float y) {
    uint32_t shown = 0;
    for (size_t i = 0; i < drawn_count; i++) {
        const drawn *it = &drawn_now[i];
        const float across = (x + 0.5f - it->position.x) / it->size.x;
        const float down = (y + 0.5f - it->position.y) / it->size.y;
        if (it->on != target || across < 0 || across >= 1 || down < 0 || down >= 1) {
            continue;
        }
        uint32_t pixel = (uint32_t)it->colour.a << 24 | (uint32_t)it->colour.r << 16 |
                         (uint32_t)it->colour.g << 8 | it->colour.b;
        if (it->drawing != LUDO_HANDLE_NONE) {
            pixel = 0xff000000U | pixel_on(it->drawing, x - it->position.x, y - it->position.y);
        } else if (it->pixels != NULL) {
            pixel = it->pixels[(size_t)(down * (float)it->height) * it->width +
                               (size_t)(across * (float)it->width)];
        }
        shown = over(shown, pixel, 16) | over(shown, pixel, 8) | over(shown, pixel, 0);
    }
    return shown;
}

uint32_t pixel_at(float x, float y) { return pixel_on(THE_CANVAS, x, y); }

/* ---- Starting and stopping -------------------------------------------------------------- */

static ludo_interp_status start(const engine *real, void *run, const ludo_host *host,
                                const ludo_host_constants *constants) {
    left_behind = (left){0};
    frame_now = 1;
    stub = host;
    ours = *host;
    ours.read_file = read_folder_file;
    ours.write_file = write_file;
    ours.decode_image = decode_image;
    ours.fill_rect = fill_rect;
    ours.fill_sprite = fill_sprite;
    forget_what_is_drawn();
    return real->start(run, &ours, constants);
}

/* Each engine is started and stopped once in a play, and both see one folder. */
static void stop(const engine *real, void *run) {
    static const char name[] = "palette.ludo";
    const ludo_folder_id the_folder = 1;
    const uint8_t *bytes = NULL;
    size_t length = 0;
    real->stop(run);
    left_behind.has_palette = stub->read_file(stub->context, the_folder, (const uint8_t *)name,
                                              sizeof name - 1, &bytes, &length) == LUDO_FILE_OK;
    if (left_behind.has_palette && length < sizeof left_behind.palette) {
        memcpy(left_behind.palette, bytes, length);
    }
}

static ludo_interp_status start_interpreted(void *run, const ludo_host *host,
                                            const ludo_host_constants *constants) {
    return start(&interpreter, run, host, constants);
}

static ludo_interp_status start_compiled(void *run, const ludo_host *host,
                                         const ludo_host_constants *constants) {
    return start(&compiled, run, host, constants);
}

static void stop_interpreted(void *run) { stop(&interpreter, run); }

static void stop_compiled(void *run) { stop(&compiled, run); }

static engine on_interpreter(void) {
    engine it = interpreter;
    it.start = start_interpreted;
    it.stop = stop_interpreted;
    return it;
}

static engine on_compiled(void) {
    engine it = compiled;
    it.start = start_compiled;
    it.stop = stop_compiled;
    return it;
}

/* ---- Playing ------------------------------------------------------------------------- */

bool plays_file(const char *file, const play *how) {
    char path[PATH];
    subject program;
    const engine first = on_interpreter();
    const engine second = on_compiled();
    path_of(path, file);
    const bool good = subject_open(&program, path) && program.checked != NULL &&
                      plays_the_same(&program, &first, &second, how);
    subject_close(&program);
    return good;
}

play tab_play(const held *script, size_t script_count, unsigned frames, const file_change *folder,
              size_t files, const char *const *shows, size_t show_count) {
    return (play){.frames = frames,
                  .script = script,
                  .script_count = script_count,
                  .changes = folder,
                  .change_count = files,
                  .shows = shows,
                  .show_count = show_count};
}

bool plays(const play *how) { return plays_file("tools.ludo", how); }

bool tab_plays(const held *script, size_t script_count, unsigned frames, const file_change *folder,
               size_t files, const char *const *shows, size_t show_count) {
    const play how = tab_play(script, script_count, frames, folder, files, shows, show_count);
    return plays(&how);
}

bool cat_leaves(const held *script, size_t script_count, unsigned frames, const char *const *shows,
                size_t show_count, const char *file, size_t writes) {
    const file_change folder[] = {CAT, THE_ANIM_LIBRARY, SPRITES};
    if (!tab_plays(script, script_count, frames, folder, COUNT(folder), shows, show_count)) {
        return false;
    }
    if (strcmp(left_behind.animation, file) != 0 || left_behind.writes != writes) {
        (void)fprintf(stderr, "after %u writes the file is\n%s", (unsigned)left_behind.writes,
                      left_behind.animation);
        return false;
    }
    return true;
}

bool never_does(const char *file, play how, const char *part) {
    char path[PATH];
    char why[1024] = "";
    subject program;
    if (!plays_file(file, &how)) {
        return false;
    }
    const engine first = on_interpreter();
    const engine second = on_compiled();
    path_of(path, file);
    how.shows = &part;
    how.show_count = 1;
    const bool does =
        !subject_open(&program, path) ||
        compare_runs((side){&first, &program}, (side){&second, &program}, &how, why, sizeof why);
    if (does) {
        (void)fprintf(stderr, "it does what it is not to: %s\n", part);
    }
    subject_close(&program);
    return !does;
}

/* ---- What is drawn ----------------------------------------------------------------- */

static char *next_line(void) {
    static char lines[LINES][LINE];
    static size_t used;
    return lines[used++ % LINES];
}

/* Adds a float as the record has it. */
static void add(char *line, const char *name, float value) {
    uint32_t bits = 0;
    const size_t at = strlen(line);
    memcpy(&bits, &value, sizeof bits);
    (void)snprintf(line + at, LINE - at, "\t%s=%.9g (0x%08lx)", name, (double)value,
                   (unsigned long)bits);
}

static void add_colour(char *line, uint32_t colour) {
    const size_t at = strlen(line);
    (void)snprintf(line + at, LINE - at, "\tpaint.r=%u\tpaint.g=%u\tpaint.b=%u\tpaint.a=255",
                   (unsigned)(colour >> 16 & 255), (unsigned)(colour >> 8 & 255),
                   (unsigned)(colour & 255));
}

static char *begin_line(const char *call) {
    char *line = next_line();
    (void)snprintf(line, LINE, "%s\ttarget=%d", call, THE_CANVAS);
    return line;
}

static void add_box(char *line, float x, float y, float w, float h) {
    add(line, "position.x", x);
    add(line, "position.y", y);
    add(line, "size.x", w);
    add(line, "size.y", h);
}

const char *filled(float x, float y, float w, float h, uint32_t colour) {
    char *line = begin_line("fill_rect");
    add_box(line, x, y, w, h);
    add_colour(line, colour);
    return line;
}

const char *outlined(float x, float y, float w, float h, float thickness, uint32_t colour) {
    char *line = begin_line("stroke_rect");
    add_box(line, x + thickness / 2, y + thickness / 2, w - thickness, h - thickness);
    add(line, "thickness", thickness);
    add_colour(line, colour);
    return line;
}

const char *line_drawn(float ax, float ay, float bx, float by, float thickness, uint32_t colour) {
    char *line = begin_line("stroke_line");
    add(line, "point_a.x", ax);
    add(line, "point_a.y", ay);
    add(line, "point_b.x", bx);
    add(line, "point_b.y", by);
    add(line, "thickness", thickness);
    add_colour(line, colour);
    return line;
}

const char *written(const char *text, float x, float y, float size, uint32_t colour) {
    char *line = begin_line("fill_text");
    const size_t at = strlen(line);
    (void)snprintf(line + at, LINE - at, "\ttext='%s'\tfont=1", text);
    add(line, "font_size", size);
    add(line, "position.x", x);
    add(line, "position.y", y);
    add(line, "anchor.x", 0);
    add(line, "anchor.y", 0);
    add_colour(line, colour);
    return line;
}

const char *see_through(const char *what, unsigned alpha) {
    char *line = next_line();
    const char *const opaque = strstr(what, "paint.a=255");
    (void)snprintf(line, LINE, "%.*spaint.a=%u", (int)(opaque - what), what, alpha);
    return line;
}

const char *in_drawer(const char *what) {
    char *line = next_line();
    const char *const from = strstr(what, "target=");
    const char *const to = strchr(from, '\t');
    (void)snprintf(line, LINE, "%.*starget=%u%s", (int)(from - what), what, THE_DRAWER, to);
    return line;
}

const char *in_frame(unsigned frame, const char *what) {
    char *line = next_line();
    (void)snprintf(line, LINE, "frame %u, %s", frame, what);
    return line;
}
