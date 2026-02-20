#ifndef MEMORY_H
#define MEMORY_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
struct memoryblock{
    int start;
    int size;
    int isFree;
    int ProcessId;
    struct memoryblock*next;
};

void InitializeMemory(struct memoryblock **p,int size);
void DisplayMemory(struct memoryblock *p);
int firstfit(struct memoryblock **p,int PID,int reqsize);
void freememory(struct memoryblock **p,int id);
void mergeblocks(struct memoryblock **p);
void mergeblocks2(struct memoryblock **p);
int bestfit(struct memoryblock **p,int PID,int reqsize);
int worstfit(struct memoryblock **p,int PID,int reqsize);
int totalFreememory(struct memoryblock *p);
struct memoryblock * LargestFreeBlock(struct memoryblock *p);
int FreeBlocks(struct memoryblock *p);
int ExternalFrag(struct memoryblock *p);
void showPerformance();
void showFullStatistics(struct memoryblock *p);
void destroymemory(struct memoryblock **p);
void resetStats();

#endif
