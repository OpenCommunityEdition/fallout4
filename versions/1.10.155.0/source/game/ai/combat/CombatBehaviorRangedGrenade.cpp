#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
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
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

extern SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc;
bool IsActorAdvancing(Actor *apActor);

CombatBlackboardKey<AITimeStamp> LastGrenadeThrowTimeStampKey("LastGrenadeThrowTimeStamp");

CombatBehaviorTreeGrenade::CombatBehaviorTreeGrenade() : CombatBehaviorTree("Grenade") {}

void CombatBehaviorTreeGrenade::Initialize() {
    CreateTree(
        AddNode("Grenade Context",
            CreateContext<CombatBehaviorContextGrenade>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)))[
            AddNode("Grenade Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Grenade Attack Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddRandomNode("Throw Grenade",
                        CreateExpression<CombatBehaviorContextGrenade>(&CombatBehaviorContextGrenade::CalcThrowChance),
                        CreateObject<CombatBehaviorGrenadeThrow>()),
                    AddConditionalSelectorNode("Throw Grenade Advancing",
                        CreateExpression(IsActorAdvancing, Attacker),
                        CreateObject<CombatBehaviorGrenadeThrow>()),
                    AddNode("Flush Target", CreateObject<CombatBehaviorGrenadeFlushTarget>()),
                    AddNode("Throw Grenade At Group", CreateObject<CombatBehaviorGrenadeThrowAtGroup>()),
                    AddNode("Grenade Idle", CreateObject<CombatBehaviorIdle>(0.5f))
                ]
            ]
        ]);
}

CombatBehaviorTreeGrenade GrenadeTree;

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

void CombatBehaviorContextGrenade::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorContextGrenade>::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    Weapon.SaveGame(apSaveGameBuffer);
    EquipIndex.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fExplosionRadius, sizeof(fExplosionRadius), 0);
    fLastThrowTimeStamp.SaveGame(apSaveGameBuffer);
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

void CombatBehaviorGrenadeThrow::Exit() {
    GetContext()->FinishThrow();
}
