#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorlowcombat.h"
#include "game/ai/combat/combatbehaviorlowcombat.local.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatLowMaxAttackDistance;

CombatBehaviorTreeLowCombat::CombatBehaviorTreeLowCombat() : CombatBehaviorTree("LowCombat") {}

void CombatBehaviorTreeLowCombat::Initialize() {
    CreateTree(
        AddNode("Low Combat Repeat", CreateObject<CombatBehaviorRepeat>())[
            AddNode("!Low Combat Selector", CreateObject<CombatBehaviorDynamicSelector<ConditionalChildSelector>>(1.0f))[
                AddValueNode("Flee Link", CreateExpression<CombatState>(&CombatState::CheckShouldFlee), CreateLink("Flee")),
                AddValueNode("Return to Combat Area Link",
                    !CreateExpression<CombatController>(&CombatController::CheckCombatArea, Attacker),
                    CreateLink("ReturnToCombatArea")),
                AddValueNode("Attack",
                    !CreateExpression<CombatState>(&CombatState::QTargetLost) &&
                        CreateExpression(static_cast<float (*)(const TESObjectREFR *, const TESObjectREFR *)>(CombatUtilities::CalculateDistanceSquared), Attacker, Target) < fCombatLowMaxAttackDistance.Float() * fCombatLowMaxAttackDistance.Float(),
                    CreateObject<CombatBehaviorAttackLow>()),
                AddValueNode("Pursue",
                    !CreateExpression<CombatState>(&CombatState::QTargetLost),
                    CreateObject<CombatBehaviorPursueTarget>()),
                AddValueNode("Search Link", CreateExpression<CombatGroup>(&CombatGroup::IsSearching), CreateLink("Search"))
            ]
        ]);
}

CombatBehaviorTreeLowCombat LowCombatTree;

void CombatBehaviorPursueTarget::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorPursueTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject *pLoad = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spPath = static_cast<CombatPath *>(pLoad);
}

#ifdef BETAVERSION
void CombatBehaviorPursueTarget::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif
