/*
 * LZ-Emu - Émulateur Game Boy
 * Copyright (C) 2026 Zelleg Lucas
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "memory.h"
#include "boolean.h"

memory initialiseMemory(const char *file) {
    memory memory = NULL;
    memory = malloc(sizeof(struct memory));
    FILE* dataGame = NULL;
    dataGame = fopen(file, "rb");
    if (dataGame != NULL) {
        memory->boolChargedRom = 0;
    }
    else {
        memory->boolChargedRom = 1;
    }
    fseek(dataGame, 0, SEEK_END);
    int tailleRom = ftell(dataGame);
    memory->rom = malloc(tailleRom * sizeof(uint8_t));
    fseek(dataGame, 0, 0);
    for (int i = 0; i<tailleRom; i++) {
        memory->rom[i] = fgetc(dataGame);
    }
    fclose(dataGame);
    return memory;
};

void destroyMemory(memory memory) {
    free(memory->rom);
    free(memory);
};

int readMemoryAdresse(memory memory, uint16_t adresse) {
    uint8_t data = -1;
    if (adresse <= 0x3FFF) {
        if (memory->boolChargedRom) {
            data = 0xFF;
        }
        else {
            data = memory->rom[adresse];
        }
    }
    else if (adresse <= 0x7FFF) {
        uint16_t ad147 = memory->rom[0x0147];
        uint16_t ad148 = memory->rom[0x0148];
        if (ad147 == 0 && ad148 == 0) {
            data = memory->rom[adresse];
        }
        else {
            data = 0xFF;
        }
    }
    else if (adresse <= 0x9FFF) {
        data = memory->vram[adresse-0x8000];
    }
    else if (adresse <= 0xBFFF) {}
    else if (adresse <= 0xCFFF) {
        data = memory->wram0[adresse-0xC000];
    }
    else if (adresse <= 0xDFFF) {
        data = memory->wramX[adresse-0xD000];
    }
    else if (adresse <= 0xFDFF) {
        int newAdresse = adresse - 0x2000;
        if (newAdresse < 0xD000) {
            data = memory->wram0[newAdresse-0xC000];
        }
        else {
            data = memory->wramX[newAdresse-0xD000];
        }
    }
    else if (adresse <= 0xFE9E) {
        data = memory->oam[adresse-0xFE00];
    }
    else if (adresse <= 0xFEFF) {
        if (True) {
            data = 0x00;
        }
        else {
            data = 0xFF;
        }
    }
    else if (adresse <= 0xFF7F) {}
    else if (adresse <= 0xFEFF) {}
    else if (adresse <= 0xFFFE) {}
    else {
        data = memory->registreIE[0];
    }
    return data;
}

void testReadMemoryAdresse(memory memory) {
    uint8_t savVram = memory->vram[0x1000];
    uint8_t savSram = memory->sram[0x1000];
    uint8_t savWram0 = memory->wram0[0xBAD];
    uint8_t savWramX = memory->wramX[0xBAD];
    uint8_t savOam = memory->oam[0x77];
    uint8_t savRegistreES = memory->registresES[0x77];
    uint8_t savHram = memory->hram[0x10];
    uint8_t savRegistreIE = memory->registreIE[0];
    memory->vram[0x1000] = 0xA1;
    memory->sram[0x1000] = 0xA2;
    memory->wram0[0xBAD] = 0xA3;
    memory->wramX[0xBAD] = 0xA4;
    memory->oam[0x77] = 0xA5;
    memory->registreIE[0] = 0xA6;
    memory->hram[0x10] = 0xA7;
    memory->registreIE[0] = 0xA8;
    printf("Test rom0 : %#x\n", readMemoryAdresse(memory, 0x2000));
    printf("Test romX : %#x\n", readMemoryAdresse(memory, 0x5000));
    printf("Test vram : %#x\n", readMemoryAdresse(memory, 0x9000));
    printf("Test sram : %#x\n", readMemoryAdresse(memory, 0xB000));
    printf("Test wram0 : %#x\n", readMemoryAdresse(memory, 0xCBAD));
    printf("Test wramX : %#x\n", readMemoryAdresse(memory, 0xDBAD));
    printf("Test Echo Ram 1 : %#x\n", readMemoryAdresse(memory, 0xEBAD));
    printf("Test Echo Ram 2 : %#x\n", readMemoryAdresse(memory, 0xFBAD));
    printf("Test OAM : %#x\n", readMemoryAdresse(memory, 0xFE77));
    printf("Test Registre ES : %#x\n", readMemoryAdresse(memory, 0xFF77));
    printf("Test HRAM : %#x\n", readMemoryAdresse(memory, 0xFF90));
    printf("Test Registre IE : %#x\n", readMemoryAdresse(memory, 0xFFFF));
    memory->vram[0x1000] = savVram;
    memory->sram[0x1000] = savSram;
    memory->wram0[0xBAD] = savWram0;
    memory->wramX[0xBAD] = savWramX;
    memory->oam[0x77] = savOam;
    memory->registresES[0x77] = savRegistreES;
    memory->hram[0x10] = savHram;
    memory->registreIE[0] = savRegistreIE;
}