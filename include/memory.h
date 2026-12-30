// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Zelleg Lucas
#include "boolean.h"
#ifndef DEF_MEMORYMAP
#define DEF_MEMORYMAP

typedef struct Memory* Memory;
struct Memory {
    uint8_t* rom;
    uint8_t version_mbc;
    uint8_t vram[8192];
    uint8_t* sram;
    uint8_t wram_0[4096];
    uint8_t wram_x[4096];
    uint8_t oam[160];
    uint8_t registre_es[128];
    uint8_t hram[127];
    uint8_t registre_ie[1];
};
Memory create_memory(const char *rom);
void destroy_memory(Memory memory);
int read_memory(Memory memory, uint16_t adresse);
void write_memory(Memory memory, uint16_t adresse, uint8_t data);
void test_read_memory(void);

#endif