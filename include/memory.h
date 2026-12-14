// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Zelleg Lucas
#include "boolean.h"
#ifndef DEF_MEMORYMAP
#define DEF_MEMORYMAP

typedef struct memory* memory;
struct memory {
    uint8_t* rom;
    uint8_t boolChargedRom;
    uint8_t vram[8192];
    uint8_t sram[8192];
    uint8_t wram0[4096];
    uint8_t wramX[4096];
    uint8_t oam[160];
    uint8_t registresES[128];
    uint8_t hram[127];
    uint8_t registreIE[1];
};
memory initialiseMemory(const char *rom);
void destroyMemory(memory memory);
int readMemoryAdresse(memory memory, uint16_t adresse);
void testReadMemoryAdresse(memory memory);

#endif