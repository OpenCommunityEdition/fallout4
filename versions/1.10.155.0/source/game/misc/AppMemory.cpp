#include "bscore/memorymanager.h"

void MemoryManager::SpecifyPools() {
    CreatePoolStore(0x40000000, 0x400000);
}
