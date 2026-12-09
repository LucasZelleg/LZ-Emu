#include <stdio.h>
#include <stdlib.h>
#include "memoryMap.h"

memoryMap initialiseMemory(void) {
    memoryMap memory = NULL;
    memory = malloc(sizeof(struct memoryMap));
    memory->rom0[0] = 10;
    return memory;
};