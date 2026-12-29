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
#include "gameBoy.h"
#include "memory.h"
#include "boolean.h"

int main(void) {
    //Test de fonction
    test_read_memory();

    //Programme Principal
    char zelda[] = "../roms/Zelda.gb";
    char mario[] = "../roms/Mario1.gb";
    char mario2[] = "../roms/Mario2.gb";
    char tetris[] = "../roms/Tetris.gb";
    char wario[] = "../roms/Wario.gb";
    GameBoy console = create_gameboy(tetris);
    printf("%#x\n", console->memory->rom[0x5876]);
    printf("Version MBC de la catouche : MBC%d\n", console->memory->version_mbc);
    destroy_gameboy(console);
    printf("░░▒▒▓▓██\n");
    return 0;
}