#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/tesforms/character/bgsequipindex.h"

void BGSEquipIndex::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
}
