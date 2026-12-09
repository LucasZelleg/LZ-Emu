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
    return 0;
}