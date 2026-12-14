// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Zelleg Lucas
#include "memory.h"
#include "boolean.h"
#ifndef DEF_GAMEBOY
#define DEF_GAMEBOY

typedef struct gameBoy* gameBoy;
struct gameBoy {
    memory memory;
};
gameBoy newGB(const char *rom);
void destroyGB(gameBoy GB);

#endif