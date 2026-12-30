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


static void type_mbc(Memory memory) {
    uint8_t octet0147 = memory->rom[0x0147];
    if (octet0147 == 0x00 || octet0147 == 0x08 || octet0147 == 0x09) {
        memory->version_mbc = 0;
    }
    else if (octet0147 == 0x01 || octet0147 == 0x03) {
        memory->version_mbc = 1;
    }
};

Memory create_memory(const char *file) {
    Memory memory = NULL;
    memory = malloc(sizeof(struct Memory));
    //Ouverture et lecture de la ROM pour la stocké en RAM
    FILE* data_game = NULL;
    data_game = fopen(file, "rb");
    fseek(data_game, 0, SEEK_END);
    int taille_rom = ftell(data_game);
    memory->rom = malloc(taille_rom * sizeof(uint8_t));
    fseek(data_game, 0, 0);
    for (int i = 0; i<taille_rom; i++) {
        memory->rom[i] = fgetc(data_game);
    }
    fclose(data_game);
    type_mbc(memory);
    return memory;
};      

void destroy_memory(Memory memory) {
    free(memory->rom);
    free(memory);
};

int read_memory(Memory memory, uint16_t adresse) {
    uint8_t data = 0xEE;
    if (adresse <= 0x3FFF) {
        //A modifié pour les MBC
        data = memory->rom[adresse];
    }
    else if (adresse <= 0x7FFF) {
        //A modifié pour les MBC
        if (memory->version_mbc == 0) {
            data = memory->rom[adresse];
        }
        else {
            data = 0xFF;
        }
    }
    else if (adresse <= 0x9FFF) {
        //A modifié pour le PPU
        data = memory->vram[adresse-0x8000];
    }
    else if (adresse <= 0xBFFF) {
        //A modifié pour les MBC
        if (memory->version_mbc == 0) {
            data = 0xFF;
        }
    }
    else if (adresse <= 0xCFFF) {
        data = memory->wram_0[adresse-0xC000];
    }
    else if (adresse <= 0xDFFF) {
        data = memory->wram_x[adresse-0xD000];
    }
    else if (adresse <= 0xFDFF) {
        int newAdresse = adresse - 0x2000;
        if (newAdresse < 0xD000) {
            data = memory->wram_0[newAdresse-0xC000];
        }
        else {
            data = memory->wram_x[newAdresse-0xD000];
        }
    }
    else if (adresse <= 0xFE9E) {
        //A modifié pour le PPU
        data = memory->oam[adresse-0xFE00];
    }
    else if (adresse <= 0xFEFF) {
        //A modifié pour le PPU
        data = 0xFF;
    }
    else if (adresse <= 0xFF7F) {
        data = memory->registre_es[adresse-0xFF00];
    }
    else if (adresse <= 0xFFFE) {
        data = memory->hram[adresse-0xFF80];
    }
    else {
        data = memory->registre_ie[0];
    }
    return data;
};

void write_memory(Memory memory, uint16_t adresse, uint8_t data) {
    if (adresse <= 0x3FFF) {}
    else if (adresse <= 0x7FFF) {}
    else if (adresse <= 0x9FFF) {}
    else if (adresse <= 0xBFFF) {}
    else if (adresse <= 0xCFFF) {}
    else if (adresse <= 0xDFFF) {}
    else if (adresse <= 0xFDFF) {}
    else if (adresse <= 0xFE9E) {}
    else if (adresse <= 0xFEFF) {}
    else if (adresse <= 0xFF7F) {}
    else if (adresse <= 0xFFFE) {}
    else (adresse <= 0xFFFF) {}
}

void test_read_memory(void) {
    Memory memory = create_memory("../roms/Tetris.gb");
    memory->vram[0x1000] = 0xA1;
    memory->wram_0[0xBAD] = 0xA3;
    memory->wram_x[0xBAD] = 0xA4;
    memory->oam[0x77] = 0xA5;
    memory->registre_es[0x77] = 0xA6;
    memory->hram[0x10] = 0xA7;
    memory->registre_ie[0] = 0xA8;
    printf("*** Test read_memory() ***\n");
    printf("Test rom0 : %#x\n", read_memory(memory, 0x2000));
    printf("Test romX : %#x\n", read_memory(memory, 0x5000));
    printf("Test vram (0xa1) : %#x\n", read_memory(memory, 0x9000));
    printf("Test sram (0xff) : %#x\n", read_memory(memory, 0xB000));
    printf("Test wram_0 (0xa3) : %#x\n", read_memory(memory, 0xCBAD));
    printf("Test wram_x (0xa4) : %#x\n", read_memory(memory, 0xDBAD));
    printf("Test Echo Ram 1 (0xa3) : %#x\n", read_memory(memory, 0xEBAD));
    printf("Test Echo Ram 2 (0xa4) : %#x\n", read_memory(memory, 0xFBAD));
    printf("Test OAM (0xa5) : %#x\n", read_memory(memory, 0xFE77));
    printf("Test Registre ES (0xa6) : %#x\n", read_memory(memory, 0xFF77));
    printf("Test HRAM (0xa7) : %#x\n", read_memory(memory, 0xFF90));
    printf("Test Registre IE (0xa8) : %#x\n", read_memory(memory, 0xFFFF));
    printf("\n");
    destroy_memory(memory);
};