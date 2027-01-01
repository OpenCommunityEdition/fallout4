#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorclosemovement.h"
#include "game/ai/combat/combatbehaviorclosemovement.local.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

CombatBehaviorTreeCloseMovement::CombatBehaviorTreeCloseMovement() : CombatBehaviorTree("CloseMovement") {}

void CombatBehaviorTreeCloseMovement::Initialize() {
    CreateTree(
        AddNode("Close Movement Context", CreateContext<CombatBehaviorContextCloseMovement>())[
            AddNode("Movement Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Movement Selector", CreateObject<CombatBehaviorChildSelector<ConditionalChildSelector>>())[
                    AddValueNode("Out of Range Movement Selector",
                        CreateExpression<CombatBehaviorContextCloseMovement>(&CombatBehaviorContextCloseMovement::CheckOutOfRange),
                        CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddConditionalSelectorNode("Fallback To Ranged",
                            CreateExpression<CombatBehaviorContextCloseMovement>(&CombatBehaviorContextCloseMovement::CheckShouldFallbackToRanged),
                            CreateObject<CombatBehaviorFallbackToRanged>()),
                        AddNode("Advance", CreateObject<CombatBehaviorAdvance>()),
                        AddNode("Surround", CreateObject<CombatBehaviorSurround>()),
                        AddRandomNode("Circle Distant",
                            CreateExpression(CombatAIFormulas::CalcCircleDistantChance, Attacker),
                            CreateObject<CombatBehaviorCircleDistant>()),
                        AddNode("Close Movement Idle", CreateObject<CombatBehaviorMovementIdle>(0.25f))
                    ],
                    AddValueNode("Out of Position Movement Selector",
                        CreateExpression<CombatBehaviorContextCloseMovement>(&CombatBehaviorContextCloseMovement::CheckOutOfPosition),
                        CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddNode("Reposition", CreateObject<CombatBehaviorReposition>()),
                        AddNode("Surround", CreateObject<CombatBehaviorSurround>()),
                        AddNode("Close Movement Idle", CreateObject<CombatBehaviorMovementIdle>(0.25f))
                    ],
                    AddValueNode("In Range Movement Selector", 1, CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddNode("Fallback/Circle Selector", CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector>>())[
                            AddValueNodeF("Fallback",
                                CreateExpression(CombatAIFormulas::CalcFallbackChance, Attacker),
                                CreateObject<CombatBehaviorFallback>()),
                            AddValueNodeF("Circle",
                                CreateExpression(CombatAIFormulas::CalcCircleChance, Attacker),
                                CreateObject<CombatBehaviorCircle>())
                        ],
                        AddRandomNode("Backoff",
                            CreateExpression(CombatAIFormulas::CalcBackoffChance),
                            CreateObject<CombatBehaviorBackoff>()),
                        AddNode("Close Movement Idle", CreateObject<CombatBehaviorMovementIdle>(0.25f))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeCloseMovement CloseMovementTree;

void CombatBehaviorContextCloseMovement::SetTargetLocation(CombatTargetLocation *apTargetLocation) {
    spTargetLocation = apTargetLocation;
}

void CombatBehaviorContextCloseMovement::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorContextCloseMovement>::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    CombatObject::Save(apSaveGameBuffer, spTargetLocation);
}

void CombatBehaviorContextCloseMovement::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorContext<CombatBehaviorContextCloseMovement>::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spTargetLocation);
}

void CombatBehaviorAdvance::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearch);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearchResult);
}

void CombatBehaviorAdvance::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearchResult);
}

#ifdef BETAVERSION
void CombatBehaviorAdvance::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorSurround::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorSurround::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

#ifdef BETAVERSION
void CombatBehaviorSurround::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorFallback::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CheckPathTimer.SaveGame(apSaveGameBuffer);
    WaitTimer.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorFallbackToRanged::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CheckPathTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorFallbackToRanged::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CheckPathTimer.LoadGame(apLoadGameBuffer);
}

#ifdef BETAVERSION
void CombatBehaviorFallbackToRanged::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorCircle::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CheckPathTimer.SaveGame(apSaveGameBuffer);
    CombatPath *pCombatPath = spPath;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, pCombatPath);
}

#ifdef BETAVERSION
void CombatBehaviorCircle::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorBackoff::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CheckPathTimer.SaveGame(apSaveGameBuffer);
    CombatPath *pCombatPath = spPath;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, pCombatPath);
}

#ifdef BETAVERSION
void CombatBehaviorBackoff::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorCircleDistant::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorCircleDistant::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

#ifdef BETAVERSION
void CombatBehaviorCircleDistant::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif
