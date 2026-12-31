# The checks of nekomata, which are built from ludo's sources. LUDO is ludo's folder: by default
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

.PHONY: check ludo version-check format format-check clean

check: version-check ludo
	@$(MAKE) --no-print-directory -j$(JOBS) -C "$(LUDO)" -f Makefile -f "$(CURDIR)/tests/ludo.mk" CC="$(TEST_CC)" \
	  HERE="$(CURDIR)" BUILD="$(CURDIR)/$(BUILT)" nekomata-tests
	@rm -rf $(PLAYED) && mkdir -p $(PLAYED) && cp -r libs tests/*.ludo $(PLAYED)
	$(BUILT)/play_library $(PLAYED)
	$(BUILT)/play_reload $(PLAYED)

# Only the default folder is moved to the commit.
ludo:
ifeq ($(LUDO),.deps/ludo)
	@tools/get-ludo.sh $(LUDO)
endif

version-check:
	@tools/check-version.sh

format: ludo
	$(CLANG_FORMAT) -i --style="file:$(LUDO)/.clang-format" tests/*.c

format-check: ludo
	$(CLANG_FORMAT) --dry-run -Werror --style="file:$(LUDO)/.clang-format" tests/*.c

clean:
	rm -rf $(BUILD)
