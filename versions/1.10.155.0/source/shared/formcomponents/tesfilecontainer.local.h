#pragma once
#include "bscore/memorymanager.h"

class TESFile;

namespace `anonymous-namespace' {

struct TESFileTempArray {
    TESFileTempArray(unsigned int);
    MemoryManager::AutoScrapBuffer Buffer;  // 0x0
    TESFile ** ppFileA;  // 0x8
    unsigned int uiSize;  // 0x10
};

}  // namespace `anonymous-namespace'
