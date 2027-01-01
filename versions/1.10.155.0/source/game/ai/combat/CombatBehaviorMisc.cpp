#include <float.h>
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviormisc.local.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

void CombatBehaviorTrackTarget::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorTrackTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

void CombatBehaviorWatchTarget::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    const_cast<CombatBehaviorWatchTarget *>(this)->CombatBehaviorIdle::SaveGame(apSaveGameBuffer);
    CombatTrackTargetAimController *pCombatTrackTargetAimController = spAimController;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        pCombatTrackTargetAimController);
}

void CombatBehaviorWatchTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorIdle::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

void CombatBehaviorFaceAngle::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&fAngle, sizeof(fAngle), 0);
    CombatObject::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorFaceAngle::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&fAngle, sizeof(fAngle));
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

CombatBehaviorDisableAim::~CombatBehaviorDisableAim() {}

void CombatBehaviorDisableAim::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorDisableAim::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

CombatBehaviorEnableBlackboardFlag::CombatBehaviorEnableBlackboardFlag(const CombatBlackboardFlag *apFlag) : pFlag(apFlag) {
}

CombatBehaviorTreeCheckUnreachableTarget::CombatBehaviorTreeCheckUnreachableTarget() : CombatBehaviorTree("CheckUnreachableTarget") {
}

void CombatBehaviorTreeCheckUnreachableTarget::Initialize() {
    CreateTree(
        AddNode("Check Unreachable Target Sequence", CreateObject<CombatBehaviorSequence>())[
            AddConditionalSequenceNode("Check Unreachable Target Initial",
                CreateExpression<CombatState>(&CombatState::QUnreachableTargetCount) > 0,
                CreateObject<CombatBehaviorCheckUnreachableTarget>()),
            AddNode("!Wait For Unreachable Target Event",
                CreateObject<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>())[
                AddNode("Check Unreachable Target", CreateObject<CombatBehaviorCheckUnreachableTarget>())
            ]
        ]);
}

CombatBehaviorTreeCheckUnreachableTarget CheckUnreachableTargetTree;

void CombatBehaviorCheckUnreachableTarget::ProcessEvent(const CombatAreaChangedEvent &arEvent) {
    if (-FLT_MAX < WaitTimer.QTargetTime())
        WaitTimer.SetTargetTime(-1.0f);
}

CombatBehaviorFollowPath::CombatBehaviorFollowPath() {
}

void CombatBehaviorFollowPath::Enter() {
    spPath->Start();
}

void CombatBehaviorFollowPath::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorFollowPath::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

#ifdef BETAVERSION
void CombatBehaviorFollowPath::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

CombatBehaviorTreeReturnToCombatArea::CombatBehaviorTreeReturnToCombatArea() : CombatBehaviorTree("ReturnToCombatArea") {
}

void CombatBehaviorTreeReturnToCombatArea::Initialize() {
    CreateTree(
        AddNode("Return To Combat Area", CreateObject<CombatBehaviorReturnToCombatArea>()));
}

CombatBehaviorTreeReturnToCombatArea ReturnToCombatAreaTree;

CombatBehaviorReturnToCombatArea::~CombatBehaviorReturnToCombatArea() {
}

bool CombatPathingGoalPolicyReturnToCombatArea::GetGoalLocation(NiPoint3 &arLocation) {
    arLocation = GoalLocation;
    return true;
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> autoRegisterCombatPathingRequestReturnToCombatArea;

void CombatPathingGoalPolicyReturnToCombatArea::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spCombatArea);
    apSaveGameBuffer->SaveData(&GoalLocation, sizeof(GoalLocation), 0);
}

void CombatPathingGoalPolicyReturnToCombatArea::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spCombatArea);
    apLoadGameBuffer->LoadData(&GoalLocation, sizeof(GoalLocation));
}

void CombatBehaviorReturnToCombatArea::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatPath *first = spPath;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, first);
    CombatArea *second = spCombatArea;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, second);
}

void CombatBehaviorReturnToCombatArea::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spCombatArea);
}

#ifdef BETAVERSION
void CombatBehaviorReturnToCombatArea::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

CombatBehaviorTreeFindValidLocation::CombatBehaviorTreeFindValidLocation() : CombatBehaviorTree("FindValidLocation") {
}

void CombatBehaviorTreeFindValidLocation::Initialize() {
    CreateTree(
        AddNode("Find Valid Location Selector", CreateObject<CombatBehaviorChildSelector<ConditionalChildSelector>>())[
            AddValueNode("Find Valid Location",
                CreateExpression<Actor>(&Actor::IsOnWaterTriangle),
                CreateObject<CombatBehaviorFindValidLocation>()),
            AddValueNode("Find Valid Large Actor Location",
                CreateExpression<Actor>(&Actor::IsOnInvalidTriangle),
                CreateObject<CombatBehaviorFindValidLocationLargeActor>()),
            AddValueNode("Find Valid Navmesh Location", 1, CreateObject<CombatBehaviorFindValidLocationOnNavmesh>())
        ]);
}

CombatBehaviorTreeFindValidLocation FindValidLocationTree;

CombatBehaviorFindValidLocation::~CombatBehaviorFindValidLocation() {}

bool CombatPathingGoalPolicyFindValidLocation::GetGoalLocation(NiPoint3 &arLocation) const {
    arLocation = GoalLocation;
    return true;
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingRequestFindValidLocation;

void CombatPathingGoalPolicyFindValidLocation::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&GoalLocation, sizeof(GoalLocation), 0);
    apSaveGameBuffer->SaveData(&ucTraversalFlags, sizeof(ucTraversalFlags), 0);
}

void CombatPathingGoalPolicyFindValidLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&GoalLocation, 12);
    apLoadGameBuffer->LoadData(&ucTraversalFlags, 1);
}

void CombatBehaviorFindValidLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorFindValidLocation::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
}

#ifdef BETAVERSION
void CombatBehaviorFindValidLocation::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

AutoRegisterCombatObject<CombatDisableActionController> registerCombatDisableActionController;

void CombatDisableActionController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hActor, 0);
}

void CombatDisableActionController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hActor);
}
