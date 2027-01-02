# The checks of nekomata and its tools, which are built from ludo's sources. LUDO is ludo's folder: by default
# .deps/ludo, at the commit that the file LUDO_COMMIT names. To work on both at once, name
# your own clone, which is taken as it is:
#
#   make check LUDO=../ludo
LUDO ?= .deps/ludo
# Any compiler that has ASan, which zig cc, ludo's own, does not.
TEST_CC ?= cc
JOBS ?= $(shell nproc)
# The version that ludo pins.
CLANG_FORMAT ?= uvx --from clang-format==18.1.8 clang-format

BUILD = build
# One for each folder of ludo: make would take the objects of another for new enough.
BUILT = $(BUILD)/$(subst /,_,$(abspath $(LUDO)))
PLAYED = $(BUILD)/played
# play_tools, and one for each other test_tools_*.c.
TOOLS_TESTS = $(patsubst tests/test_%.c,play_%,$(wildcard tests/test_tools*.c))
TEST ?= play_tools

.PHONY: check $(TOOLS_TESTS:%=run-%) run-play_library run-play_reload tools-test played ludo version-check format format-check clean

check: version-check ludo
	@$(MAKE) --no-print-directory -j$(JOBS) -C "$(LUDO)" -f Makefile -f "$(CURDIR)/tests/ludo.mk" CC="$(TEST_CC)" \
	  HERE="$(CURDIR)" BUILD="$(CURDIR)/$(BUILT)" nekomata-tests
	@$(MAKE) --no-print-directory played
	@$(MAKE) --no-print-directory -j$(JOBS) --output-sync=target run-play_library run-play_reload $(TOOLS_TESTS:%=run-%)

# They write files beside what they play, so each has a copy of its own.
run-play_library run-play_reload $(TOOLS_TESTS:%=run-%): run-%:
	@rm -rf $(PLAYED)_$* && cp -r $(PLAYED) $(PLAYED)_$*
	$(BUILT)/$* $(PLAYED)_$*

# One program of the tools' tests, with nothing else: make tools-test TEST=play_tools
tools-test: ludo played
	@$(MAKE) --no-print-directory -j$(JOBS) -C "$(LUDO)" -f Makefile -f "$(CURDIR)/tests/ludo.mk" CC="$(TEST_CC)" \
	  HERE="$(CURDIR)" BUILD="$(CURDIR)/$(BUILT)" "$(CURDIR)/$(BUILT)/$(TEST)"
	$(BUILT)/$(TEST) $(PLAYED)

# What the tests play: the library and the tools as they stand here, and a palette that a game has.
played:
	@rm -rf $(PLAYED) && mkdir -p $(PLAYED) && cp -r libs tools tools.ludo tests/*.ludo $(PLAYED)
	@cp "$(LUDO)/examples/rooftops/palette.ludo" $(PLAYED)/rooftops_palette.ludo

# Only the default folder is moved to the commit.
ludo:
ifeq ($(LUDO),.deps/ludo)
	@tools/get-ludo.sh $(LUDO)
endif

version-check:
	@tools/check-version.sh

format: ludo
	$(CLANG_FORMAT) -i --style="file:$(LUDO)/.clang-format" tests/*.[ch]

format-check: ludo
	$(CLANG_FORMAT) --dry-run -Werror --style="file:$(LUDO)/.clang-format" tests/*.[ch]

clean:
	rm -rf $(BUILD)
