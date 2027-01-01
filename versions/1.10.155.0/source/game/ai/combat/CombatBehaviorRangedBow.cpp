#include "bsmain/setting.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorrangedbow.h"
#include "game/ai/combat/combatbehaviorrangedbow.local.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatRangedBowProjectileFiringArc;

CombatBehaviorTreeBow::CombatBehaviorTreeBow() : CombatBehaviorTree("Bow") {}

void CombatBehaviorTreeBow::Initialize() {
    CreateTree(
        AddNode("Bow Context",
            CreateContext<CombatBehaviorContextBow>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)))[
            AddNode("Bow Attack Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Bow Attack Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddRandomNode("Bow Attack",
                        CreateExpression(CombatAIFormulas::CalcRangedBowAttackChance, Attacker),
                        CreateObject<CombatBehaviorBowAttack>()),
                    AddNode("Bow Attack Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                ]
            ]
        ]);
}

CombatBehaviorTreeBow BowTree;

bool CombatBehaviorContextBow::CheckRange() const {
    if (spAimController)
        return spAimController->CheckRange();
    return true;
}

bool CombatBehaviorContextBow::CheckAim() const {
    if (spAimController)
        return spAimController->CheckAim(fCombatRangedBowProjectileFiringArc.Float());
    return true;
}

void CombatBehaviorContextBow::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorContextBow>::SaveGame(apSaveGameBuffer);
    EquipIndex.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorContextBow::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorContext<CombatBehaviorContextBow>::LoadGame(apLoadGameBuffer);
    EquipIndex.LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

void CombatBehaviorBowAttack::Exit() {
    GetContext()->LowerBow();
}

void CombatBehaviorBowAttack::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    HoldBowTimer.SaveGame(apSaveGameBuffer);
    BowDrawnTimeStamp.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorBowAttack::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    HoldBowTimer.LoadGame(apLoadGameBuffer);
    BowDrawnTimeStamp.LoadGame(apLoadGameBuffer);
}
