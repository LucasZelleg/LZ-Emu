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
#include "gameBoy.h"
#include "memoryMap.h"

int main(void) {
    char zelda[] = "../roms/Zelda.gb";
    char mario[] = "../roms/Mario1.gb";
    char mario2[] = "../roms/Mario2.gb";
    char tetris[] = "../roms/Tetris.gb";
    char wario[] = "../roms/Wario.gb";
    gameBoy console = newGB(tetris);
    printf("0x0000 : %d\n", console->memory->rom0[0]);
    printf("OUI\n");
    int valeur[16];
    for (int i = 0; i<16; i++) {
        valeur[i] = fgetc(console->rom);
    }
    printf("________________________________\n");
    for (int i = 0; i<16; i++) {
        printf("%d\n", valeur[i]);
    }
    destroyGB(console);
    return 0;
}