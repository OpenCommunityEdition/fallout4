#include "game/ai/combat/combatdefs.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

void CombatRange::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&fMinRange, sizeof(fMinRange), 0);
    apSaveGameBuffer->SaveData(&fMaxRange, sizeof(fMaxRange), 0);
}

void CombatRange::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fMaxRange, 4, 4);
}
