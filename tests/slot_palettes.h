/* A palette of three palette slots, and what the tools are to make of it. test_tools_slots.c has
   the tools write each of these, and test_reload.c plays a game through them. */
#ifndef NEKOMATA_SLOT_PALETTES_H
#define NEKOMATA_SLOT_PALETTES_H

#define THREE_SLOTS                                                                                \
    "use \"nekomata\"\n\npub const SLOTS: [3]nekomata.PaletteSlot = {\n"                           \
    "  { name = \"sky\",  painted = 0x000001, colour = 0x123456 },\n"                              \
    "  { name = \"sun\",                      colour = 0xffec27 },\n"                              \
    "  { name = \"moon\",                     colour = 0xc2c3c7 },\n}\n\n"                         \
    "pub fn sky() -> $.Color   nekomata.colour(SLOTS[0]) end\n"                                    \
    "pub fn sun() -> $.Color   nekomata.colour(SLOTS[1]) end\n"                                    \
    "pub fn moon() -> $.Color  nekomata.colour(SLOTS[2]) end\n"

/* The first one went to the end. */
#define SKY_MOVED                                                                                  \
    "use \"nekomata\"\n\npub const SLOTS: [3]nekomata.PaletteSlot = {\n"                           \
    "  { name = \"sun\",                      colour = 0xffec27 },\n"                              \
    "  { name = \"moon\",                     colour = 0xc2c3c7 },\n"                              \
    "  { name = \"sky\",  painted = 0x000001, colour = 0x123456 },\n}\n\n"                         \
    "pub fn sun() -> $.Color   nekomata.colour(SLOTS[0]) end\n"                                    \
    "pub fn moon() -> $.Color  nekomata.colour(SLOTS[1]) end\n"                                    \
    "pub fn sky() -> $.Color   nekomata.colour(SLOTS[2]) end\n"

#define SUN_RENAMED                                                                                \
    "use \"nekomata\"\n\npub const SLOTS: [3]nekomata.PaletteSlot = {\n"                           \
    "  { name = \"sky\",  painted = 0x000001, colour = 0x123456 },\n"                              \
    "  { name = \"glow\",                     colour = 0xffec27 },\n"                              \
    "  { name = \"moon\",                     colour = 0xc2c3c7 },\n}\n\n"                         \
    "pub fn sky() -> $.Color   nekomata.colour(SLOTS[0]) end\n"                                    \
    "pub fn glow() -> $.Color  nekomata.colour(SLOTS[1]) end\n"                                    \
    "pub fn moon() -> $.Color  nekomata.colour(SLOTS[2]) end\n"

#define SUN_DELETED                                                                                \
    "use \"nekomata\"\n\npub const SLOTS: [2]nekomata.PaletteSlot = {\n"                           \
    "  { name = \"sky\",  painted = 0x000001, colour = 0x123456 },\n"                              \
    "  { name = \"moon\",                     colour = 0xc2c3c7 },\n}\n\n"                         \
    "pub fn sky() -> $.Color   nekomata.colour(SLOTS[0]) end\n"                                    \
    "pub fn moon() -> $.Color  nekomata.colour(SLOTS[1]) end\n"

/* With the colour of the one before it. */
#define ONE_ADDED                                                                                  \
    "use \"nekomata\"\n\npub const SLOTS: [4]nekomata.PaletteSlot = {\n"                           \
    "  { name = \"sky\",      painted = 0x000001, colour = 0x123456 },\n"                          \
    "  { name = \"sun\",                          colour = 0xffec27 },\n"                          \
    "  { name = \"moon\",                         colour = 0xc2c3c7 },\n"                          \
    "  { name = \"colour_4\",                     colour = 0xc2c3c7 },\n}\n\n"                     \
    "pub fn sky() -> $.Color       nekomata.colour(SLOTS[0]) end\n"                                \
    "pub fn sun() -> $.Color       nekomata.colour(SLOTS[1]) end\n"                                \
    "pub fn moon() -> $.Color      nekomata.colour(SLOTS[2]) end\n"                                \
    "pub fn colour_4() -> $.Color  nekomata.colour(SLOTS[3]) end\n"

#define ONE_INSERTED                                                                               \
    "use \"nekomata\"\n\npub const SLOTS: [4]nekomata.PaletteSlot = {\n"                           \
    "  { name = \"sky\",      painted = 0x000001, colour = 0x123456 },\n"                          \
    "  { name = \"colour_2\",                     colour = 0x123456 },\n"                          \
    "  { name = \"sun\",                          colour = 0xffec27 },\n"                          \
    "  { name = \"moon\",                         colour = 0xc2c3c7 },\n}\n\n"                     \
    "pub fn sky() -> $.Color       nekomata.colour(SLOTS[0]) end\n"                                \
    "pub fn colour_2() -> $.Color  nekomata.colour(SLOTS[1]) end\n"                                \
    "pub fn sun() -> $.Color       nekomata.colour(SLOTS[2]) end\n"                                \
    "pub fn moon() -> $.Color      nekomata.colour(SLOTS[3]) end\n"

#endif
