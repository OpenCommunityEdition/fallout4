#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern CombatBlackboardKey<CombatSuppressiveFireBehavior *> CombatSuppressiveFireBehaviorKey;

CombatBlackboardKey<CombatSuppressiveFireBehavior *> CombatSuppressiveFireBehaviorKey("SuppressiveFireBehavior");

namespace {

AutoRegisterCombatObject<CombatSuppressiveFireBehavior> registerCombatSuppressiveFireBehavior;

}  // namespace

CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior() {
    ClearSuppressor();
}

void CombatSuppressiveFireBehavior::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&ThreatLocation, sizeof(ThreatLocation), 0);
    apSaveGameBuffer->SaveFormID(hSuppressor, 0);
    apSaveGameBuffer->SaveFormID(hRequester, 0);
    apSaveGameBuffer->SaveDataEndian(&eType, sizeof(eType), sizeof(eType), 0);
    Flags.SaveGame(apSaveGameBuffer);
    WaitTimer.SaveGame(apSaveGameBuffer);
}

void CombatSuppressiveFireBehavior::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&ThreatLocation, sizeof(ThreatLocation));
    apLoadGameBuffer->LoadFormID(hSuppressor);
    apLoadGameBuffer->LoadFormID(hRequester);
    apLoadGameBuffer->LoadDataEndian(&eType, sizeof(eType), sizeof(eType));
    Flags.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
}

bool CombatTacticalUtilities::IsSuppressing(Actor *apActor) {
    CombatSuppressiveFireBehavior *psuppressiveFireBehavior = 0;
    return apActor->QCombatController() && apActor->QCombatController()->QCombatBlackboard()->Get(CombatSuppressiveFireBehaviorKey,
        psuppressiveFireBehavior) && psuppressiveFireBehavior && psuppressiveFireBehavior->QSuppressor()
        && psuppressiveFireBehavior->GetRefCount() >= (psuppressiveFireBehavior->QSelfSuppression() ? 1 : 2);
}

bool CombatTacticalUtilities::CheckAlternateTarget(Actor &arActor, Actor &arTarget, TESObjectREFR &arAlternateTarget,
    const CombatRange &arRange) {
    float val = CalculateAlternateTargetDPS(arActor, arTarget, arAlternateTarget, arRange);
    return val > 0.0f;
}
