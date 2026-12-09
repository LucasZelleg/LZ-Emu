#include "memoryMap.h"
#ifndef DEF_GAMEBOY
#define DEF_GAMEBOY

typedef struct gameBoy* gameBoy;
struct gameBoy {
    memoryMap memory;
};
struct gameBoy;
gameBoy newGB();

#endif