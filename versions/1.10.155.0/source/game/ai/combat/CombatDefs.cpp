#include "game/ai/combat/combatdefs.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"

void CombatRange::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fMaxRange, 4, 4);
}
