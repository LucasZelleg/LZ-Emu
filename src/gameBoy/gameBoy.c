#include <stdio.h>
#include <stdlib.h>
#include "memoryMap.h"
#include "gameBoy.h"

gameBoy newGB(void) {
    gameBoy GB = NULL;
    GB = malloc(sizeof(struct gameBoy));
    GB->memory = initialiseMemory();
    return GB;
};