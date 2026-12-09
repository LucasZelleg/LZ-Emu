#include <stdio.h>
#include <stdlib.h>
#include "memoryMap.h"
#include "gameBoy.h"

gameBoy newGB(const char *rom) {
    gameBoy GB = NULL;
    GB = malloc(sizeof(struct gameBoy));
    GB->rom = fopen(rom, "rb");
    GB->memory = initialiseMemory();
    return GB;
};