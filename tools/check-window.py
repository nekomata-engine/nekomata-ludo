#!/usr/bin/env python3
"""Changes running games from the tools, all in real windows.

    tools/check-window.py LUDO_BINARY LUDO_FOLDER

`make window-check` builds the first from the second. It plays a copy of a game in one window and the tools on
its folder in another, works the tools by mouse and keyboard, and looks for the change in the game's picture:

- Rooftops, ludo's example, gets another colour;
- the cat of examples/animation walks with another time, and animation files are made, renamed and deleted.

All else about the tools is tested without a window, by `make check`.

Each window has an X server of its own, as there is no window manager to share one out. It needs Xvfb,
libXtst and a Vulkan driver, for which Mesa's software one will do.
"""

import ctypes
import importlib.util
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parent.parent

# Rooftops' dark blue is its sky and its cat: one in code, the other in a PNG.
BEFORE, AFTER = "1d2b53", "f0a050"
DARK_BLUE_SWATCH, HEX_FIELD = (236, 218), (1010, 313)  # on the tools' canvas
ENTER, CONTROL = 0xff0d, 0xffe3  # X's numbers for the keys

# The tab Animation, where a ms is half a pixel.
ANIMATION_TAB = (200, 40)
WALK_EDGE, WALK_EDGE_LATER = (500, 310), (1000, 310)  # the first block's right edge, and a second later
NEW_FILE, RENAME_FILE, DELETE_FILE = (125, 590), (125, 621), (125, 652)
WALK_BEFORE, WALK_AFTER = b"sprite = 1, ms = 150, event", b"sprite = 1, ms = 1150, event"

LONGEST = 1.0  # seconds from Enter in the tools to the game's picture
ENOUGH = 1000  # pixels of a colour, which no edge or letter has


sys.dont_write_bytecode = True  # ludo's folder stays as it is
failures = 0


def check(holds, what, shown=""):
    global failures
    if not holds:
        failures += 1
        print(f"check-window: {what}\n{shown}", file=sys.stderr)


def rgb(digits):
    return tuple(bytes.fromhex(digits))


def load_check_play(ludo_folder):
    """ludo's own check in a window, which has the means to look at a screen and press keys."""
    spec = importlib.util.spec_from_file_location("check_play", ludo_folder / "tools/check-play.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def display_class(play):
    class Display(play.Screen):
        """A screen on a server of its own, with a mouse that goes to a place."""

        def __init__(self):
            ready, tell = os.pipe()
            self.server = subprocess.Popen(
                ["Xvfb", "-displayfd", str(tell), "-screen", "0", "1280x720x24", "-nolisten", "tcp"],
                pass_fds=[tell], stderr=subprocess.DEVNULL)
            os.close(tell)
            with os.fdopen(ready) as said:
                number = said.readline().strip()
            if not number:
                sys.exit("check-window: Xvfb did not start")
            self.name = f":{number}"
            # Screen takes the display from the environment, and has only keys.
            before = os.environ.get("DISPLAY")
            os.environ["DISPLAY"] = self.name
            super().__init__()
            del os.environ["DISPLAY"]
            if before is not None:
                os.environ["DISPLAY"] = before
            self.test.XTestFakeMotionEvent.argtypes = [
                ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_ulong]
            self.test.XTestFakeButtonEvent.argtypes = [
                ctypes.c_void_p, ctypes.c_uint, ctypes.c_int, ctypes.c_ulong]

        def settle(self):
            """Until the program has had a few frames to see it."""
            self.x.XSync(self.display, 0)
            time.sleep(0.1)

        def point(self, place):
            self.test.XTestFakeMotionEvent(self.display, 0, *place, 0)
            self.settle()

        def turn_button(self, down):
            self.test.XTestFakeButtonEvent(self.display, 1, down, 0)
            self.settle()

        def click(self, place):
            self.drag(place, place)

        def drag(self, start, end):
            self.point(start)
            self.turn_button(1)
            self.point(end)
            self.turn_button(0)

        def type(self, text):
            for letter in text:
                self.press(ord(letter))

        def turn_key(self, keysym, down):
            """Sends it down or up, and does not wait."""
            code = self.x.XKeysymToKeycode(self.display, keysym)
            self.test.XTestFakeKeyEvent(self.display, code, down, 0)
            self.x.XSync(self.display, 0)

        def press_with_control(self, letter):
            self.turn_key(CONTROL, 1)
            self.press(ord(letter))
            self.turn_key(CONTROL, 0)

        def shows(self, colour):
            return self.count(rgb(colour)) > ENOUGH

        def longest_still(self, seconds):
            """For how long its picture stayed as it was, at the longest, in so many seconds."""
            shown, longest = None, 0.0
            begun = since = time.monotonic()
            while time.monotonic() - begun < seconds:
                picture = self.pixels(0, 720)
                now = time.monotonic()
                if picture != shown:
                    shown, since = picture, now
                longest = max(longest, now - since)
                time.sleep(0.01)
            return longest

        def close(self):
            self.x.XCloseDisplay(self.display)
            self.server.terminate()
            self.server.wait()

    return Display


def recolour(play, game, tools, palette):
    """One colour, there and back."""
    original = palette.read_bytes()
    check(play.wait_until(lambda: game.shows(BEFORE)), "Rooftops does not show its dark blue")
    check(play.wait_until(lambda: tools.shows(BEFORE)), "the tools do not show Rooftops' palette")
    check(not game.shows(AFTER), "Rooftops has the new colour before it was chosen")
    if failures:
        return

    tools.click(DARK_BLUE_SWATCH)
    tools.click(HEX_FIELD)
    tools.type(AFTER)
    check(palette.read_bytes() == original, "the file changed before Enter")
    begun = time.monotonic()
    tools.turn_key(ENTER, 1)
    came = play.wait_until(lambda: game.shows(AFTER))
    took = time.monotonic() - begun
    tools.turn_key(ENTER, 0)
    print(f"from Enter in the tools to the game's picture: {took:.2f} s")
    check(came, "the new colour does not reach the game")
    check(took < LONGEST, f"the new colour took longer than {LONGEST} s to reach the game")
    check(game.count(rgb(BEFORE)) == 0, "a part of the game has the old colour still: its sky or its cat")
    recoloured = re.sub(rb"(\"dark_blue\".* colour = )0x1d2b53", rb"\g<1>0x" + AFTER.encode(), original)
    check(palette.read_bytes() == recoloured, "the file has another change than that colour",
          palette.read_text(encoding="utf-8"))

    tools.press_with_control("z")
    check(play.wait_until(lambda: game.shows(BEFORE)), "Ctrl+Z does not reach the game")
    check(palette.read_bytes() == original, "Ctrl+Z does not give the file that there was")


def retime(play, game, tools, folder):
    """The cat's walk, there and back. With its first block at 150 ms the picture changes all the time, and at
    1150 ms the cat stands on one foot for most of it."""
    cat = folder / "animations/cat.ludo"
    original = cat.read_bytes()
    check(play.wait_until(lambda: game.shows(BEFORE)), "the cat's game shows nothing")
    game.turn_key(ord("a"), 1)  # to the left edge, where it walks on
    time.sleep(2.5)
    still = game.longest_still(2.0)
    check(still < 0.4, f"the cat does not walk: its picture stood still for {still:.2f} s")

    tools.click(ANIMATION_TAB)
    tools.drag(WALK_EDGE, WALK_EDGE_LATER)
    check(cat.read_bytes() == original.replace(WALK_BEFORE, WALK_AFTER),
          "the file has another change than that time", cat.read_text(encoding="utf-8"))
    time.sleep(LONGEST)
    still = game.longest_still(3.0)
    print(f"the walk's first frame lasts 1.15 s, and the game's picture stands still for {still:.2f} s")
    check(0.6 < still < 1.2, f"the cat does not walk with the new time: its picture stood still for {still:.2f} s")

    tools.press_with_control("z")
    check(cat.read_bytes() == original, "Ctrl+Z does not give the file that there was")
    time.sleep(LONGEST)
    still = game.longest_still(2.0)
    check(still < 0.4, f"Ctrl+Z does not reach the game: its picture stood still for {still:.2f} s")
    game.turn_key(ord("a"), 0)


def work_on_files(play, tools, folder):
    """One is made and named, gets another name, and is deleted. The cat's stays."""
    def has(*names):
        return play.wait_until(lambda: sorted(it.stem for it in folder.glob("animations/*")) == sorted(names))

    tools.click(NEW_FILE)
    check(has("anim_1", "cat"), "New file makes no anim_1")  # its name is open, to be typed over
    tools.type("dog")
    tools.press(ENTER)
    check(has("cat", "dog"), "the new file does not get the name that was typed")
    tools.click(RENAME_FILE)
    tools.type("cow")
    tools.press(ENTER)
    check(has("cat", "cow"), "Rename does not rename it")
    tools.click(DELETE_FILE)
    check(has("cat", "cow"), "it is gone after one click on Delete")
    tools.click(DELETE_FILE)
    check(has("cat"), "Delete does not delete it")


def play_beside(play, Display, ludo, game_folder, game_file, work):
    """`work` gets the game's window, the one of the tools, and the copy of the folder that both have."""
    displays, running = [], []
    with tempfile.TemporaryDirectory() as temporary:
        folder = Path(temporary) / game_folder.name
        shutil.copytree(game_folder, folder)

        def start(name, *arguments):
            display = Display()
            displays.append(display)
            environment = dict(os.environ, DISPLAY=display.name, SDL_AUDIO_DRIVER="dummy",
                               XDG_DATA_HOME=f"{temporary}/data")
            running.append((name, subprocess.Popen([ludo, *arguments], env=environment,
                                                   stderr=subprocess.PIPE)))
            return display

        try:
            game = start(game_file, folder / game_file)
            tools = start("the tools", "tool", ROOT / "tools.ludo", folder)
            work(game, tools, folder)
        finally:
            for name, program in running:
                check(program.poll() is None, f"{name} ended")
                program.kill()
                said = program.communicate()[1].decode()
                check(said == "", f"{name} said something", said)
            for display in displays:
                display.close()


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: tools/check-window.py LUDO_BINARY LUDO_FOLDER")
    ludo, ludo_folder = (Path(it).resolve() for it in sys.argv[1:])
    play = load_check_play(ludo_folder)
    Display = display_class(play)

    def work_on_the_cat(game, tools, folder):
        retime(play, game, tools, folder)
        work_on_files(play, tools, folder)

    play_beside(play, Display, ludo, ludo_folder / "examples/rooftops", "rooftops.ludo",
                lambda game, tools, folder: recolour(play, game, tools, folder / "palette.ludo"))
    play_beside(play, Display, ludo, ROOT / "examples/animation", "animation.ludo", work_on_the_cat)
    if failures:
        sys.exit(1)
    print("check-window: ok")


if __name__ == "__main__":
    main()
