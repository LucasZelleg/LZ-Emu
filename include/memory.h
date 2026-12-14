// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Zelleg Lucas
#ifndef DEF_MEMORYMAP
#define DEF_MEMORYMAP

typedef struct memory* memory;
struct memory {
    int* rom;
    int boolChargedRom;
    int vram[8192];
    int sram[8192];
    int wram0[4096];
    int wranX[4096];
    int oam[160];
    int registresES[128];
    int hram[127];
    int registreIE[1];
};
memory initialiseMemory(const char *rom);
void destroyMemory(memory memory);
int readMemoryAdesse(memory memory, int adresse);

#endif