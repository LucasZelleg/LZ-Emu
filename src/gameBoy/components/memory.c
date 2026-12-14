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
#include "memory.h"

memory initialiseMemory(const char *file) {
    memory memory = NULL;
    memory = malloc(sizeof(struct memory));
    FILE* roms = NULL;
    roms = fopen(file, "rb");
    if (roms != NULL) {
        memory->boolChargedRom = 0;
    }
    else {
        memory->boolChargedRom = 1;
    }
    fseek(roms, 0, SEEK_END);
    int tailleRom = ftell(roms);
    memory->rom = malloc(tailleRom * sizeof(int));
    fseek(roms, 0, 0);
    for (int i = 0; i<tailleRom; i++) {
        memory->rom[i] = fgetc(roms);
    }
    fclose(roms);
    return memory;
};

void destroyMemory(memory memory) {
    free(memory->rom);
    free(memory);
};

int readMemoryAdesse(memory memory, int adresse) {
    int data;
    if (adresse <= 16383) {//3FFF
        if (memory->boolChargedRom) {
            data = 255;
        }
        else {
            data = memory->rom[adresse];
        }
    }
    else if (adresse <= 32767) {}//7FFF
    else if (adresse <= 40959) {}//9FFF
    else if (adresse <= 49151) {}//BFFF
    else if (adresse <= 53247) {}//CFFF
    else if (adresse <= 65023) {}//FDFF
    else if (adresse <= 65182) {}//FE9E
    else if (adresse <= 65279) {}//FEFF
    else if (adresse <= 65407) {}//FF7F
    else if (adresse <= 65534) {}//FFFE
    else if (adresse <= 65535) {}//FFFF
    else {
        data = -1;
    }
    return data;
}