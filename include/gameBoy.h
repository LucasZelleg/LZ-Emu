#include "memoryMap.h"
#ifndef DEF_GAMEBOY
#define DEF_GAMEBOY

typedef struct gameBoy* gameBoy;
struct gameBoy {
    FILE* rom;
    memoryMap memory;
};
gameBoy newGB(const char *rom);

#endif