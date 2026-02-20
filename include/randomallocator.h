#ifndef RANDOM_ALLOCATOR_H
#define RANDOM_ALLOCATOR_H
#include "memory.h"

void simulateWorkLoad(struct memoryblock **p,int operations,int strategytype);

void runExperiment(struct memoryblock **p,int memorysize, int operations);

#endif



