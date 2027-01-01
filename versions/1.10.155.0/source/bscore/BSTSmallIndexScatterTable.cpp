#include "bscore/bstsmallindexscattertable.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"

void BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(unsigned int *apTableA, unsigned int auiCount) {
    for (unsigned int i = 0; i < auiCount; ++i)
        apTableA[i] = 0xFFFFFFFF;
}

void BSTSmallIndexScatterTableUtil::DeleteTable(unsigned int *apTable) {
    if (apTable == uiInvalidTableA)
        return;
    ourFree(apTable);
}

unsigned int BSTSmallIndexScatterTableUtil::RoundUp(unsigned int auiSize) {
    --auiSize;
    auiSize |= auiSize >> 1;
    auiSize |= auiSize >> 2;
    auiSize |= auiSize >> 4;
    auiSize |= auiSize >> 8;
    auiSize |= auiSize >> 16;
    return auiSize + 1;
}
