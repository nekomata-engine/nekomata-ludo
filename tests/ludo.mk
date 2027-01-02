# How the tests are built, read after ludo's own Makefile and in its folder, so that the lists of
# ludo's sources and the warnings are ludo's. The root Makefile passes HERE, this repository, and
# BUILD, a folder in it. Every path of ours is absolute.
# What ludo's interpreter gives back, ludo's own checks fill and look through in each frame, for mistakes
# in the interpreter. Here that took more than half of the time, and ASan still sees a use of it.
TEST_SAN = $(filter-out -DLUDO_ARENA_POISON,$(SAN))
TEST_CFLAGS = $(ALL_CFLAGS) $(TEST_SAN) -Isrc/driver/tests -Isrc/platform/include
TEST_HEADERS = $(HEADERS) $(DRIVER_HEADERS) $(COMPILER_HEADERS) $(wildcard src/driver/tests/*.h) \
               src/platform/include/ludo_platform.h $(HERE)/tests/ludo.mk
OBJECTS = $(patsubst %.c,$(BUILD)/objects/%.o,$(1))
# A program for each tests/test_tools*.c.
TOOLS_TESTS = $(patsubst $(HERE)/tests/test_%.c,$(BUILD)/play_%,$(wildcard $(HERE)/tests/test_tools*.c))

.PHONY: nekomata-tests
nekomata-tests: $(BUILD)/play_library $(BUILD)/play_reload $(TOOLS_TESTS)

# -w: warnings about ludo are for ludo's checks to give.
$(BUILD)/objects/%.o: %.c $(TEST_HEADERS)
	@mkdir -p $(@D)
	@$(CC) $(TEST_CFLAGS) -w -c -o $@ $<

$(BUILD)/objects/ours/%.o: $(HERE)/tests/%.c $(wildcard $(HERE)/tests/*.h) $(TEST_HEADERS)
	@mkdir -p $(@D)
	@$(CC) $(TEST_CFLAGS) -c -o $@ $<

$(BUILD)/play_library: $(BUILD)/objects/ours/test_library.o $(call OBJECTS,$(COMPARE_SRC) $(COMPILER_SRC) $(LIB_SRC))
	$(CC) $(TEST_SAN) -o $@ $^ $(LDLIBS)

$(BUILD)/play_reload: $(BUILD)/objects/ours/test_reload.o $(call OBJECTS,$(TURN_SRC) $(COMPILER_SRC) $(LIB_SRC))
	$(CC) $(TEST_SAN) -o $@ $^ $(LDLIBS)

$(TOOLS_TESTS): $(BUILD)/play_%: $(BUILD)/objects/ours/test_%.o $(BUILD)/objects/ours/tools_play.o \
                $(call OBJECTS,$(COMPARE_SRC) $(COMPILER_SRC) $(LIB_SRC))
	$(CC) $(TEST_SAN) -o $@ $^ $(LDLIBS)
