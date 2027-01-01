#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/combat/combatbehaviormovementrequest.local.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern BSFixedString CombatMovementResource;

CombatBlackboardFlag CombatBlackboardDisableMovementRequestFlag("Disable Movement Request", 3);
AutoRegisterCombatObject<CombatMovementRequestFollowActor> registerCombatMovementRequestFollowActor;

CombatBehaviorTreeMovementRequest::CombatBehaviorTreeMovementRequest() : CombatBehaviorTree("MovementRequest") {}

void CombatBehaviorTreeMovementRequest::Initialize() {
    CreateTree(
        AddNode("Movement Request Context", CreateContext<CombatBehaviorContextMovementRequest>())[
            AddNode("Wait For Movement Request", CreateObject<CombatBehaviorWaitForMovementRequest>())[
                AddNode("Acquire Movement Resource Sequence", CreateObject<CombatBehaviorSequence>())[
                    AddConditionalSequenceNode("Check Movement Request Disabled",
                        CreateExpression<CombatBlackboard>(&CombatBlackboard::CheckFlag, &CombatBlackboardDisableMovementRequestFlag),
                        EvaluateFunction(CreateExpression<CombatBehaviorContextMovementRequest>(&CombatBehaviorContextMovementRequest::ClearRequest))),
                    AddNode("Acquire Movement Resource",
                        CreateObject<CombatBehaviorAcquireResource>(CombatMovementResource, CombatBehaviorResource::CRITICAL))[
                        AddNode("Movement Request", CreateObject<CombatBehaviorMovementRequest>())
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeMovementRequest MovementRequestTree;

void CombatBehaviorContextMovementRequest::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,
        CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spRequest);
}

void CombatBehaviorContextMovementRequest::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest,
        CombatBehaviorContextBase> >::LoadGame(apLoadGameBuffer);
    CombatSharedObject *pLoad = CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spRequest = static_cast<CombatMovementRequest *>(pLoad);
}

#ifdef BETAVERSION
void CombatBehaviorMovementRequest::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spRequest)
        spRequest->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorMovementRequest::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spRequest);
}

void CombatBehaviorMovementRequest::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatSharedObject *pLoad = CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer,
        BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    spRequest = static_cast<CombatMovementRequest *>(pLoad);
    if (!spRequest)
        CombatBehaviorController::QCurrentThread()->Abort();
}

void CombatMovementRequest::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);
}

void CombatMovementRequest::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    Flags.LoadGame(apLoadGameBuffer);
}

CombatMovementRequestFollowActor::CombatMovementRequestFollowActor() : CombatMovementRequest(LOW), fDistance(0.0f) {}

#ifdef BETAVERSION
void CombatMovementRequestFollowActor::DisplayDebugText(const CombatDebugText &arDebugText) const {
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif
