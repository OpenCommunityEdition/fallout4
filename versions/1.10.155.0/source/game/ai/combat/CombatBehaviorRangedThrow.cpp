#include "bsmain/setting.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorrangedthrow.h"
#include "game/ai/combat/combatbehaviorrangedthrow.local.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

extern SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc;

CombatBehaviorTreeThrow::CombatBehaviorTreeThrow() : CombatBehaviorTree("Throw") {}

void CombatBehaviorTreeThrow::Initialize() {
    CreateTree(
        AddNode("Throw Context",
            CreateContext<CombatBehaviorContextThrow>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)))[
            AddNode("Throw Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Throw Attack Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddRandomNode("Throw",
                        CreateExpression<CombatBehaviorContextThrow>(&CombatBehaviorContextThrow::CalcThrowChance),
                        CreateObject<CombatBehaviorThrow>()),
                    AddNode("Throw Idle", CreateObject<CombatBehaviorIdle>(0.5f))
                ]
            ]
        ]);
}

CombatBehaviorTreeThrow ThrowTree;

void CombatBehaviorContextThrow::FinishThrow() {
    if (spAimController)
        spAimController->StopFiring();
}

bool CombatBehaviorContextThrow::CheckDetection() const {
    return CombatBehaviorController::QCurrentThread()->QController()->QCombatController()->GetCombatState()->QTargetKnown();
}

bool CombatBehaviorContextThrow::CheckRange() const {
    if (spAimController)
        return spAimController->CheckRange();
    return true;
}

bool CombatBehaviorContextThrow::CheckAim() const {
    if (spAimController)
        return spAimController->CheckAim(fCombatRangedThrowProjectileFiringArc.Float());
    return true;
}

void CombatBehaviorContextThrow::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,
        CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    Weapon.SaveGame(apSaveGameBuffer);
    EquipIndex.SaveGame(apSaveGameBuffer);
    fLastThrowTimeStamp.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorContextThrow::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController *>(pLoad);
    Weapon.LoadGame(apLoadGameBuffer);
    EquipIndex.LoadGame(apLoadGameBuffer);
    fLastThrowTimeStamp.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorThrow::Exit() {
    GetContext()->FinishThrow();
}
