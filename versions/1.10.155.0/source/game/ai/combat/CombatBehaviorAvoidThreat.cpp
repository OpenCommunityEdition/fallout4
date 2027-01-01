#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavioravoidthreat.h"
#include "game/ai/combat/combatbehavioravoidthreat.local.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern BSFixedString CombatMovementResource;

void CombatBehaviorTreeAvoidThreat::Initialize() {
    CreateTree(
        AddNode("Wait For Threat", CreateObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>())[
            AddNode("Avoid Threat Context", CreateContext<CombatBehaviorContextAvoidThreat>())[
                AddNode("Avoid Threat Selector", CreateObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>())[
                    AddNode("Process Threats",
                        EvaluateFunction(!CreateExpression<CombatBehaviorContextAvoidThreat>(&CombatBehaviorContextAvoidThreat::ProcessThreats))),
                    AddConditionalSelectorNode("Check Should Evade",
                        CreateExpression<CombatBehaviorContextAvoidThreat>(&CombatBehaviorContextAvoidThreat::CheckShouldEvade),
                        CreateObject<CombatBehaviorAcquireResource>(CombatMovementResource, CombatBehaviorResource::CRITICAL,
                            CombatBehaviorAcquireResource::INTERRUPT))[
                        AddNode("Evade Threat", CreateObject<CombatBehaviorEvadeThreat>())
                    ],
                    AddConditionalSelectorNode("Check Should Dodge",
                        CreateExpression<CombatBehaviorContextAvoidThreat>(&CombatBehaviorContextAvoidThreat::CheckShouldDodge),
                        CreateObject<CombatBehaviorAcquireResource>(CombatMovementResource, CombatBehaviorResource::CRITICAL,
                            CombatBehaviorAcquireResource::INTERRUPT))[
                        AddValueNode("Dodge Selector",
                            CreateExpression<CombatBehaviorContextAvoidThreat>(&CombatBehaviorContextAvoidThreat::CheckShouldUseCover),
                            CreateObject<CombatBehaviorChildSelector<IndexChildSelector>>())[
                            AddNode("Dodge Threat", CreateObject<CombatBehaviorDodgeThreat>()),
                            AddNode("Dodge Threat Using Cover", CreateObject<CombatBehaviorAvoidThreatCover>())
                        ]
                    ],
                    AddConditionalSelectorNode("Check Should Avoid",
                        CreateExpression<CombatBehaviorContextAvoidThreat>(&CombatBehaviorContextAvoidThreat::CheckShouldAvoid),
                        CreateObject<CombatBehaviorAcquireResource>(CombatMovementResource, CombatBehaviorResource::CRITICAL,
                            CombatBehaviorAcquireResource::INTERRUPT))[
                        AddNode("Avoid Threat Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                            AddConditionalSelectorNode("Avoid Threat Using Cover",
                                CreateExpression<CombatBehaviorContextAvoidThreat>(&CombatBehaviorContextAvoidThreat::CheckShouldUseCover),
                                CreateObject<CombatBehaviorAvoidThreatCover>()),
                            AddNode("Avoid Threat Sequence", CreateObject<CombatBehaviorSequence>())[
                                AddNode("Avoid Threat", CreateObject<CombatBehaviorAvoidThreat>()),
                                AddNode("Reset Movement Resource", CreateObject<CombatBehaviorResetResource>(CombatMovementResource))
                            ]
                        ]
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeAvoidThreat AvoidThreatTree;

void CombatBehaviorContextAvoidThreat::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat,
        CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    CombatThreat *pCombatThreat = spThreat;
    unsigned int uiValue;
    if (pCombatThreat)
        uiValue = pCombatThreat->QThreatID();
    else
        uiValue = 0;
    apSaveGameBuffer->SaveFormID(uiValue, 0);
}

void CombatBehaviorEvadeThreat::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorAvoidThreatBase::LoadGame(apLoadGameBuffer);
}

#ifdef BETAVERSION
void CombatBehaviorEvadeThreat::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

CombatPathingGoalPolicyAvoidThreat::CombatPathingGoalPolicyAvoidThreat(Actor *apActor,
    float afCurrentThreatScore) : fCurrentThreatScore(afCurrentThreatScore), fActorHealth(apActor->GetHealth()) {
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingGoalPolicyAvoidThreat;

void CombatPathingGoalPolicyAvoidThreat::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&fCurrentThreatScore, sizeof(fCurrentThreatScore), 0);
    apSaveGameBuffer->SaveData(&fActorHealth, sizeof(fActorHealth), 0);
}

void CombatPathingGoalPolicyAvoidThreat::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&fCurrentThreatScore, 4);
    apLoadGameBuffer->LoadData(&fActorHealth, 4);
}

void CombatBehaviorAvoidThreatCover::Update() {
    if (AITimer::QTimer() - WaitTimer.QStartTime() >= WaitTimer.QTargetTime())
        CombatBehaviorController::QCurrentThread()->Ascend();
}

void CombatBehaviorAvoidThreatCover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorAvoidThreatBase::LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
}
