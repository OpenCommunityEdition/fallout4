#include "game/savegame/buffers/bgsloadformbuffer.h"

namespace {

void LoadValueData(BGSLoadFormBuffer *apLoadGameBuffer, float &arIntoData) {
    apLoadGameBuffer->LoadDataEndian(&arIntoData, 4, 4);
}

}  // namespace
