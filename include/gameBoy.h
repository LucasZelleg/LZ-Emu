// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Zelleg Lucas
#include "memory.h"
#include "boolean.h"
#ifndef DEF_GAMEBOY
#define DEF_GAMEBOY

typedef struct GameBoy* GameBoy;
struct GameBoy {
    Memory memory;
};
GameBoy create_gameboy(const char *rom);
void destroy_gameboy(GameBoy GB);

#endif