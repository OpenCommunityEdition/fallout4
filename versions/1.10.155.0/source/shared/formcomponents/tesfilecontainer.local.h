#pragma once
#include "bscore/memorymanager.h"

class TESFile;

namespace {

struct TESFileTempArray {
    TESFileTempArray(unsigned int);
    MemoryManager::AutoScrapBuffer Buffer;
    TESFile **ppFileA;
    unsigned int uiSize;
};

}
