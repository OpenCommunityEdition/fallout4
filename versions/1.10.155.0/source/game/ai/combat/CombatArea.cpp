#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/tesforms/world/bgsworldlocation.h"

extern const unsigned short usCombatAreaShapeIDConst;
namespace CombatMathUtilities { void Save(BGSSaveGameBuffer *, const Shape &); }

CombatArea::~CombatArea() {}

void CombatArea::Update() {}

unsigned short CombatArea::GetShapeID() {
    return usCombatAreaShapeIDConst;
}

void CombatArea::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {}

bool CombatAreaShape::CheckLocation(const BGSWorldLocation &arLocation, float afBufferRadius) const {
    if (arLocation.GetSpace() == pSpace)
        return CheckLocation(arLocation.GetPoint(), afBufferRadius);
    return false;
}

void CombatAreaShape::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatArea::SaveGame(apSaveGameBuffer);
    CombatMathUtilities::Save(apSaveGameBuffer, Shape.QShape());
    apSaveGameBuffer->SaveFormID(pSpace, 0);
}
