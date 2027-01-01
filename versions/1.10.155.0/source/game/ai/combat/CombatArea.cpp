#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern const unsigned short usCombatAreaShapeIDConst;
namespace CombatMathUtilities { void Save(BGSSaveGameBuffer *, const Shape &); }
extern bool bActive;

CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> > CombatAreaInvalidatedAreaSetKey("CombatAreaInvalidatedAreaSet");

namespace {

AutoRegisterCombatObject<CombatAreaShape> registerCombatAreaShape;
AutoRegisterCombatObject<CombatAreaReference> registerCombatAreaReference;
AutoRegisterCombatObject<CombatAreaStandard> registerCombatAreaStandard;
AutoRegisterCombatObject<CombatAreaHoldPosition> registerCombatAreaHoldPosition;

}  // namespace

CombatArea::~CombatArea() {}

void CombatArea::Update() {}

unsigned short CombatArea::GetShapeID() {
    return usCombatAreaShapeIDConst;
}

void CombatArea::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pOwner, 0);
    apSaveGameBuffer->SaveDataEndian(&ePriority, sizeof(ePriority), sizeof(ePriority), 0);
    apSaveGameBuffer->SaveData(&bEnabled, sizeof(bEnabled), 0);
    apSaveGameBuffer->SaveData(&bActive, sizeof(bActive), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatArea::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {}

bool CombatAreaShape::CheckLocation(const BGSWorldLocation &arLocation, float afBufferRadius) const {
    if (arLocation.GetSpace() == pSpace)
        return CheckLocation(arLocation.GetPoint(), afBufferRadius);
    return false;
}

bool CombatAreaShape::CheckLocation(const BSPathingLocation &arPathingLocation, float afBufferRadius) const {
    bool bResult = false;
    if (arPathingLocation.GetCell().GetPtr()
        && static_cast<PathingCell *>(arPathingLocation.GetCell().GetPtr())->GetParentSpace() == pSpace)
        bResult = CheckLocation(arPathingLocation.GetLocation(), afBufferRadius);
    return bResult;
}

void CombatAreaShape::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatArea::SaveGame(apSaveGameBuffer);
    CombatMathUtilities::Save(apSaveGameBuffer, Shape.QShape());
    apSaveGameBuffer->SaveFormID(pSpace, 0);
}

void CombatAreaShape::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatArea::LoadGame(apLoadGameBuffer);
    CombatMathUtilities::Load(apLoadGameBuffer, *reinterpret_cast<CombatMathUtilities::Shape *>(&Shape));
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    pSpace = TESForm::GetFormByNumericID(iformID);
}

void CombatAreaStandard::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    const_cast<CombatAreaStandard *>(this)->CombatArea::SaveGame(apSaveGameBuffer);
    CombatMathUtilities::Save(apSaveGameBuffer, *reinterpret_cast<const CombatMathUtilities::Shape *>(&Shape));
    apSaveGameBuffer->SaveFormID(pSpace, 0);
    apSaveGameBuffer->SaveData(&fBaseRadius, 4, 0);
}
