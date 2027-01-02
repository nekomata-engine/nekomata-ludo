#include "tools_play.h"

#include "ludo_compiler.h"

#include <stdio.h>
#include <string.h>

enum { PATH = 4096, LINE = 512, LINES = 256 };

left left_behind;
bool reads_fail;
static const char *folder;

/* ---- A program of tests --------------------------------------------------------------- */

bool tools_begin(int argc, char **argv) {
    if (argc != 2 || !ludo_compiler_runs_here()) {
        (void)fputs("usage: play_tools FOLDER, on Linux on x86-64\n", stderr);
        return false;
    }
    folder = argv[1];
    return true;
}

static void path_of(char *out, const char *file) {
    (void)snprintf(out, PATH, "%s/%s", folder, file);
}

const char *rooftops(void) {
    static char text[8192];
    char path[PATH];
    if (text[0] == '\0') {
        path_of(path, "rooftops_palette.ludo");
        FILE *file = fopen(path, "rb");
        if (file == NULL || fread(text, 1, sizeof text - 1, file) == 0) {
            (void)fprintf(stderr, "cannot read %s\n", path);
        }
        if (file != NULL) {
            (void)fclose(file);
        }
    }
    return text;
}

/* ---- Engines that tell what the folder has at the end --------------------------------- */

static const ludo_host *stub;
static ludo_host ours;

static ludo_file_status write_file(void *context, ludo_folder_id id, const uint8_t *path,
                                   size_t path_length, const uint8_t *bytes, size_t length) {
    left_behind.writes++;
    return stub->write_file(context, id, path, path_length, bytes, length);
}

static ludo_file_status read_folder_file(void *context, ludo_folder_id id, const uint8_t *path,
                                         size_t path_length, const uint8_t **bytes,
                                         size_t *length) {
    return reads_fail ? LUDO_FILE_FAILED
                      : stub->read_file(context, id, path, path_length, bytes, length);
}

static ludo_interp_status start(const engine *real, void *run, const ludo_host *host,
                                const ludo_host_constants *constants) {
    left_behind = (left){0};
    stub = host;
    ours = *host;
    ours.read_file = read_folder_file;
    ours.write_file = write_file;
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

bool plays(const play *how) { return plays_file("tools.ludo", how); }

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

bool is_taken_by_ludo(const char *text) {
    char path[PATH];
    subject program;
    path_of(path, "palette.ludo");
    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        return false;
    }
    const bool wrote = fputs(text, file) >= 0;
    if (fclose(file) != 0 || !wrote) {
        return false;
    }
    const bool good = subject_open(&program, path) && program.checked != NULL;
    subject_close(&program);
    return good;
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
    (void)snprintf(line, LINE, "%s\ttarget=3", call);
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

const char *in_frame(unsigned frame, const char *what) {
    char *line = next_line();
    (void)snprintf(line, LINE, "frame %u, %s", frame, what);
    return line;
}
