// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Zelleg Lucas
#ifndef DEF_MEMORYMAP
#define DEF_MEMORYMAP

typedef struct memoryMap* memoryMap;
struct memoryMap {
    int rom0[16384];
    int romX[16384];
    int vram[8192];
    int sram[8192];
    int wram0[4096];
    int wranX[4096];
    int oam[160];
    int registresES[128];
    int hram[127];
    int registreIE[1];
};
memoryMap initialiseMemory();
void destroyMemory(memoryMap memory);

#endif