#!/usr/bin/env python3
"""Recolours a running game from the tools, both in real windows.

    tools/check-window.py LUDO_BINARY LUDO_FOLDER

`make window-check` builds the first from the second. It plays a copy of Rooftops, ludo's example, in one
window and the tools on its folder in another, changes one colour by mouse and keyboard, and looks for it in
the game's picture. All else about the tools is tested without a window, by `make check`.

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

        def click(self, place):
            self.test.XTestFakeMotionEvent(self.display, 0, *place, 0)
            self.settle()
            for down in (1, 0):
                self.test.XTestFakeButtonEvent(self.display, 1, down, 0)
                self.settle()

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


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: tools/check-window.py LUDO_BINARY LUDO_FOLDER")
    ludo, ludo_folder = (Path(it).resolve() for it in sys.argv[1:])
    play = load_check_play(ludo_folder)
    Display = display_class(play)
    displays, running = [], []
    with tempfile.TemporaryDirectory() as temporary:
        folder = Path(temporary) / "rooftops"
        shutil.copytree(ludo_folder / "examples/rooftops", folder)

        def start(name, *arguments):
            display = Display()
            displays.append(display)
            environment = dict(os.environ, DISPLAY=display.name, SDL_AUDIO_DRIVER="dummy",
                               XDG_DATA_HOME=f"{temporary}/data")
            running.append((name, subprocess.Popen([ludo, *arguments], env=environment,
                                                   stderr=subprocess.PIPE)))
            return display

        try:
            game = start("Rooftops", folder / "rooftops.ludo")
            tools = start("the tools", "tool", ROOT / "tools.ludo", folder)
            recolour(play, game, tools, folder / "palette.ludo")
        finally:
            for name, program in running:
                check(program.poll() is None, f"{name} ended")
                program.kill()
                said = program.communicate()[1].decode()
                check(said == "", f"{name} said something", said)
            for display in displays:
                display.close()
    if failures:
        sys.exit(1)
    print("check-window: ok")


if __name__ == "__main__":
    main()
