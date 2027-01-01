#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorrangedgun.h"
#include "game/ai/combat/combatbehaviorrangedgun.local.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc;
extern BSFixedString CombatMovementResource;

CombatBehaviorTreeGun::CombatBehaviorTreeGun() : CombatBehaviorTree("Gun") {}

bool CombatBehaviorContextGun::CheckRange() const {
    if (pCurrentAimController)
        return pCurrentAimController->CheckRange();
    return true;
}

bool CombatBehaviorContextGun::IsSuppressing() const {
    return pCurrentAimController != spAimController;
}

bool CombatBehaviorContextGun::ShouldStartSuppression() const {
    return spSuppressionAimController && pCurrentAimController == spAimController &&
        !CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->GetCombatState()->QTargetLOS() &&
        CalcSuppressiveFireTime() > 0.0f && spSuppressionAimController->CheckRange() &&
        spSuppressionAimController->CheckAim(fCombatRangedGunSuppressionFiringArc.Float());
}

bool CombatBehaviorContextGun::ShouldStopSuppression() const {
    return pCurrentAimController != spAimController &&
        CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->GetCombatState()->QTargetLOS() &&
        spAimController->CheckRange() && spAimController->CheckAim(fCombatRangedGunProjectileFiringArc.Float());
}

void CombatBehaviorContextGun::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,
        CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spSuppressionAimController);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        pCurrentAimController);
    Weapon.SaveGame(apSaveGameBuffer);
    EquipIndex.SaveGame(apSaveGameBuffer);
    TargetUpdateTimer.SaveGame(apSaveGameBuffer);
    GunStateUpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorContextGun::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController *>(pLoad);
    CombatObject *pLoad2 = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spSuppressionAimController = static_cast<CombatProjectileAimController *>(pLoad2);
    pCurrentAimController = static_cast<CombatProjectileAimController *>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager,
        BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    EquipIndex.LoadGame(apLoadGameBuffer);
    TargetUpdateTimer.LoadGame(apLoadGameBuffer);
    GunStateUpdateTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorGunBurstFire::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    UpdateTimer.SaveGame(apSaveGameBuffer);
    FireTimer.SaveGame(apSaveGameBuffer);
    CooldownTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorGunBurstFire::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    UpdateTimer.LoadGame(apLoadGameBuffer);
    FireTimer.LoadGame(apLoadGameBuffer);
    CooldownTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorGunFire::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    WaitTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorGunFire::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    WaitTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorGunFireCharge::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    WaitTimer.SaveGame(apSaveGameBuffer);
    ChargeTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorGunFireCharge::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    WaitTimer.LoadGame(apLoadGameBuffer);
    ChargeTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorGunReloadBehindCover::Exit() {
    NiPointer<CombatBehaviorResource> spPointer(0);
    if (CombatBehaviorController::QCurrentThread()->QController()->GetResource(CombatMovementResource, spPointer))
        spPointer->ForceReleaseResource(CombatBehaviorController::QCurrentThread());
}

void CombatBehaviorGunReloadBehindCover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
    apLoadGameBuffer->LoadDataEndian(&StartLocation, 12, 4);
}
