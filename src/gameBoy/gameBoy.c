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
#include "gameBoy.h"
#include "boolean.h"

/**

*/
GameBoy create_gameboy(const char *rom) {
    GameBoy gameboy = NULL;
    gameboy = malloc(sizeof(struct GameBoy));
    gameboy->memory = create_memory(rom);
    return gameboy;
};

void destroy_gameboy(GameBoy gameboy) {
    destroy_memory(gameboy->memory);
    free(gameboy);
}