#include <stdio.h>
#include <stdlib.h>
#include "gameBoy.h"
#include "memoryMap.h"

int main(void) {
    gameBoy console = newGB();
    printf("0x0000 : %d\n", console->memory->rom0[0]);
    return 0;
}