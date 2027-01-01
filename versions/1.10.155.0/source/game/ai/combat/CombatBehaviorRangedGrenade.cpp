#include "bsmain/setting.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorrangedgrenade.h"
#include "game/ai/combat/combatbehaviorrangedgrenade.local.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

extern SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc;

CombatBehaviorTreeGrenade::CombatBehaviorTreeGrenade() : CombatBehaviorTree("Grenade") {}

void CombatBehaviorContextGrenade::FinishThrow() {
    if (spAimController)
        spAimController->StopFiring();
}

bool CombatBehaviorContextGrenade::CheckDetection() const {
    return CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->GetCombatState()->QTargetKnown();
}

bool CombatBehaviorContextGrenade::CheckRange() const {
    if (spAimController)
        return spAimController->CheckRange();
    return true;
}

bool CombatBehaviorContextGrenade::CheckAim() const {
    if (spAimController)
        return spAimController->CheckAim(fCombatRangedGrenadeProjectileFiringArc.Float());
    return true;
}

void CombatBehaviorContextGrenade::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGrenade,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController *>(pLoad);
    Weapon.LoadGame(apLoadGameBuffer);
    EquipIndex.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fExplosionRadius, 4, 4);
    fLastThrowTimeStamp.LoadGame(apLoadGameBuffer);
}
