#include "bsanimation/bshkbanimationgraph.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathinglosmap.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingspace.h"
#include "bspathfinding/bspathmanager.local.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementmessage.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflankingmovement.h"
#include "game/ai/combat/combatbehaviorflankingmovement.local.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/tesforms/objects/tesobject.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatFlankingLocationGridSize;
PathingRequestFly *GetPtr(const BSTSmartPointer<PathingRequestFly> &aPtr);
PathingRequestFlyAction *GetPtr(const BSTSmartPointer<PathingRequestFlyAction> &aPtr);
PathingRequestFlyHover *GetPtr(const BSTSmartPointer<PathingRequestFlyHover> &aPtr);
PathingRequestFlyLand *GetPtr(const BSTSmartPointer<PathingRequestFlyLand> &aPtr);
PathingRequestFlyOrbit *GetPtr(const BSTSmartPointer<PathingRequestFlyOrbit> &aPtr);
CombatNavmeshSearch *GetPtr(const BSTSmartPointer<CombatNavmeshSearch> &aPtr);
IMovementPlayIdleResult *GetPtr(const BSTSmartPointer<IMovementPlayIdleResult> &aPtr);
MovementAgent *GetPtr(const BSTSmartPointer<MovementAgent> &aPtr);
MovementMessage *GetPtr(const BSTSmartPointer<MovementMessage> &aPtr);
BSResource::ICacheDriveOp *GetPtr(const BSTSmartPointer<BSResource::ICacheDriveOp> &aPtr);
CombatPathingRequest *GetPtr(const BSTSmartPointer<CombatPathingRequest> &aPtr);
BSPathingLOSMap *GetPtr(const BSTSmartPointer<BSPathingLOSMap> &aPtr);
BSPathingSolution *GetPtr(const BSTSmartPointer<BSPathingSolution> &aPtr);
BSPathingSpace *GetPtr(const BSTSmartPointer<BSPathingSpace> &aPtr);
const BSPathingDoor *GetPtr(const BSTSmartPointer<BSPathingDoor const > &aPtr);
BSNavmesh *GetPtr(const BSTSmartPointer<BSNavmesh> &aPtr);
BSPathingDoor *GetPtr(const BSTSmartPointer<BSPathingDoor> &aPtr);
PathingRequest *GetPtr(const BSTSmartPointer<PathingRequest> &aPtr);
BShkbAnimationGraph *GetPtr(const BSTSmartPointer<BShkbAnimationGraph> &aPtr);
BSPathingCell *GetPtr(const BSTSmartPointer<BSPathingCell> &aPtr);
BSPathingLockData *GetPtr(const BSTSmartPointer<BSPathingLockData> &aPtr);
BSPathingRequest *GetPtr(const BSTSmartPointer<BSPathingRequest> &aPtr);
BSMultiStreamInstanceTriShape *GetPtr(const BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount> &aPtr);
TBO_InstanceData *GetPtr(const BSTSmartPointer<TBO_InstanceData> &aPtr);
NavMesh *GetPtr(const BSTSmartPointer<NavMesh> &aPtr);
QueuedFile *GetPtr(const BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> &aPtr);
BSResource::SDirectory2::Cursor *GetPtr(const BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> &aPtr);
IMovementParameters *GetPtr(const BSTSmartPointer<IMovementParameters> &aPtr);
hkbAnimationBindingWithTriggers *GetPtr(const BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> &aPtr);
hkbBehaviorGraph *GetPtr(const BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> &aPtr);
BSResource::SDirectory2::Cursor *GetPtr(const BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> &aPtr);
NiBinaryStream *GetPtr(const BSTSmartPointer<NiBinaryStream, BSTSmartPointerAutoPtr> &aPtr);
PathingTaskData *GetPtr(const BSTSmartPointer<PathingTaskData> &aPtr);

CombatBehaviorTreeFlankingMovement::CombatBehaviorTreeFlankingMovement() : CombatBehaviorTree("FlankingMovement") {
}

void CombatBehaviorTreeFlankingMovement::Initialize() {
    CreateTree(
        AddNode("Flanking Movement Context", CreateContext<CombatBehaviorContextFlankingMovement>())[
            AddNode("Flank Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Flank Sequence", CreateObject<CombatBehaviorSequence>())[
                    AddConditionalSequenceNode("Stalk",
                        CreateExpression<CombatBehaviorContextFlankingMovement>(&CombatBehaviorContextFlankingMovement::CheckShouldStalk),
                        CreateObject<CombatBehaviorStalk>()),
                    AddConditionalSequenceNode("Distract",
                        CreateExpression<CombatBehaviorContextFlankingMovement>(&CombatBehaviorContextFlankingMovement::CheckShouldDistract),
                        CreateObject<CombatBehaviorDistract>()),
                    AddNode("Flank Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddNode("Flank", CreateObject<CombatBehaviorFlank>()),
                        AddNode("Chase", CreateObject<CombatBehaviorChase>()),
                        AddNode("Flank Distant", CreateObject<CombatBehaviorFlankDistant>()),
                        AddNode("Watch Target", CreateObject<CombatBehaviorWatchTarget>(1.0f))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeFlankingMovement FlankingMovementTree;

void CombatBehaviorContextFlankingMovement::SetTargetLocation(CombatTargetLocation *apTargetLocation) {
    spTargetLocation = apTargetLocation;
}

void CombatBehaviorContextFlankingMovement::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorContextFlankingMovement>::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spTargetLocation);
}

void CombatBehaviorContextFlankingMovement::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorContext<CombatBehaviorContextFlankingMovement>::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spTargetLocation);
}

CombatFlankingSearchData::CombatFlankingSearchData() {}

const NiPoint3 &CombatFlankingSearchData::QGoalLocation() const {
    return GoalLocation;
}

const NiPoint3 &CombatFlankingSearchData::QStartDirection() const {
    return StartDirection;
}

float CombatFlankingSearchData::QStartAngle() const {
    return fStartAngle;
}

float CombatFlankingSearchData::QGoalAngle() const {
    return fGoalAngle;
}

float CombatFlankingSearchData::QFlankDistance() const {
    return fFlankDistance;
}

float CombatFlankingSearchData::QRange() const {
    return fRange;
}

unsigned int CombatFlankingSearchData::QDirection() const {
    return uiDirection;
}

void CombatFlankingSearchData::SetDirection(unsigned int auiDirection) {
    uiDirection = auiDirection;
}

float CombatFlankingSearchData::QCurrentAngle() const {
    return fCurrentAngle;
}

void CombatFlankingSearchData::SetCurrentAngle(float afValue) {
    fCurrentAngle = afValue;
}

void CombatFlankingSearchData::SetGoalAngle(float afValue) {
    fGoalAngle = afValue;
}

const NiPoint3 &CombatFlankingSearchData::QChosenLocation() const {
    return ChosenLocation;
}

void CombatFlankingSearchData::SetChosenLocation(const NiPoint3 &arLocation) {
    ChosenLocation = arLocation;
}

AutoRegisterCombatObject<CombatFlankingSearchData> registerCombatFlankingSearchData;

void CombatFlankingSearchData::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&StartLocation, sizeof(StartLocation), 0);
    apSaveGameBuffer->SaveData(&GoalLocation, sizeof(GoalLocation), 0);
    apSaveGameBuffer->SaveData(&StartDirection, sizeof(StartDirection), 0);
    apSaveGameBuffer->SaveData(&ChosenLocation, sizeof(ChosenLocation), 0);
    apSaveGameBuffer->SaveData(&fStartAngle, sizeof(fStartAngle), 0);
    apSaveGameBuffer->SaveData(&fGoalAngle, sizeof(fGoalAngle), 0);
    apSaveGameBuffer->SaveData(&fCurrentAngle, sizeof(fCurrentAngle), 0);
    apSaveGameBuffer->SaveData(&fStartDistance, sizeof(fStartDistance), 0);
    apSaveGameBuffer->SaveData(&fFlankDistance, sizeof(fFlankDistance), 0);
    apSaveGameBuffer->SaveData(&fRange, sizeof(fRange), 0);
    apSaveGameBuffer->SaveData(&uiDirection, sizeof(uiDirection), 0);
}

void CombatFlankingSearchData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&StartLocation, 12);
    apLoadGameBuffer->LoadData(&GoalLocation, 12);
    apLoadGameBuffer->LoadData(&StartDirection, 12);
    apLoadGameBuffer->LoadData(&ChosenLocation, 12);
    apLoadGameBuffer->LoadData(&fStartAngle, 4);
    apLoadGameBuffer->LoadData(&fGoalAngle, 4);
    apLoadGameBuffer->LoadData(&fCurrentAngle, 4);
    apLoadGameBuffer->LoadData(&fStartDistance, 4);
    apLoadGameBuffer->LoadData(&fFlankDistance, 4);
    apLoadGameBuffer->LoadData(&fRange, 4);
    apLoadGameBuffer->LoadData(&uiDirection, 4);
}

CombatPathingGoalPolicyFlank::CombatPathingGoalPolicyFlank(CombatFlankingSearchData *apSearchData, CombatTargetLocationSearch *apTargetLocationSearch) :
    CombatPathingGoalPolicyFindTargetLocation(apTargetLocationSearch),
    spSearchData(apSearchData) {
}

void CombatPathingGoalPolicyFlank::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    const_cast<CombatPathingGoalPolicyFlank *>(this)->CombatPathingGoalPolicyFindTargetLocation::SaveGame(apSaveGameBuffer);
    CombatFlankingSearchData *pCombatFlankingSearchData = spSearchData;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        pCombatFlankingSearchData);
}

void CombatPathingGoalPolicyFlank::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spSearchData);
}

CombatPathingSearchPolicyFlank::CombatPathingSearchPolicyFlank(CombatFlankingSearchData *apSearchData, CombatTargetLocationSearch *apTargetLocationSearch) :
    spSearchData(apSearchData),
    spTargetLocationSearch(apTargetLocationSearch) {
}

namespace {

unsigned int GetLocationKey(const NiPoint3 &arLocation, unsigned int auiDirection) {
    return (static_cast<int>(1.0f / fCombatFlankingLocationGridSize.Float() * arLocation.y) & 0x3FFF) << 4 | ((static_cast<int>(1.0f / fCombatFlankingLocationGridSize.Float() * arLocation.x) << 18) & ~0x3FFFF) | (auiDirection & 0xF);
}

}  // namespace

void CombatPathingSearchPolicyFlank::SetupSearchData() {
    spSearchData->Setup(pSearch->QBuilder().QStartLocation().GetLocation(), pSearch->QRequest()->GetDestination().GetLocation());
}

void CombatPathingSearchPolicyFlank::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathingSearchPolicyStandard::SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearch);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spSearchData);
}

void CombatPathingSearchPolicyFlank::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingSearchPolicyStandard::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
    CombatObject::Load(apLoadGameBuffer, spSearchData);
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank, CombatPathDestinationActor> autoRegisterCombatPathFlank;

void CombatBehaviorFlank::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearch);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearchResult);
}

void CombatBehaviorFlank::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearchResult);
}

#ifdef BETAVERSION
void CombatBehaviorFlank::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorChase::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearch);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spTargetLocationSearchResult);
}

void CombatBehaviorChase::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearchResult);
}

#ifdef BETAVERSION
void CombatBehaviorChase::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorStalk::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    StalkTimer.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
}

CombatPathingGoalPolicyFlankDistant::CombatPathingGoalPolicyFlankDistant(float afFlankDistance) {
    pSearch = 0;
    StartLocation = NiPoint3::ZERO;
    GoalLocation = NiPoint3::ZERO;
    fFlankDistance = afFlankDistance;
}

bool CombatPathingGoalPolicyFlankDistant::GetGoalLocation(NiPoint3 &) {
    return false;
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> autoRegisterCombatPathingGoalPolicyFlankDistant;

void CombatPathingGoalPolicyFlankDistant::Setup(CombatNavmeshSearch *apSearch) {
    CombatPathingGoalPolicy::Setup(apSearch);
    StartLocation = apSearch->QRequest()->QStart().QLocation().GetLocation();
    GoalLocation = apSearch->QRequest()->GetDestination().GetLocation();
    apSearch->QBuilder().QPath()->SetRequestGoalUnused(true);
}

void CombatPathingGoalPolicyFlankDistant::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&StartLocation, sizeof(StartLocation), 0);
    apSaveGameBuffer->SaveData(&GoalLocation, sizeof(GoalLocation), 0);
    apSaveGameBuffer->SaveData(&fFlankDistance, sizeof(fFlankDistance), 0);
}

void CombatPathingGoalPolicyFlankDistant::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&StartLocation, 12);
    apLoadGameBuffer->LoadData(&GoalLocation, 12);
    apLoadGameBuffer->LoadData(&fFlankDistance, 4);
}

void CombatBehaviorFlankDistant::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatPath *first = spPath;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, first);
    CombatDisableAimController *second = spAimController;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, second);
}

void CombatBehaviorFlankDistant::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

#ifdef BETAVERSION
void CombatBehaviorFlankDistant::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

CombatPathingGoalPolicyDistract::CombatPathingGoalPolicyDistract(CombatFlankingSearchData *apSearchData) : spSearchData(apSearchData) {}

void CombatPathingGoalPolicyDistract::Setup(CombatNavmeshSearch *apSearch) {
    CombatPathingGoalPolicy::Setup(apSearch);
    SetupGoal(apSearch->QRequest().GetPtr());
}

void CombatPathingGoalPolicyDistract::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spSearchData);
}

void CombatPathingGoalPolicyDistract::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spSearchData);
}

CombatPathingSearchPolicyDistract::CombatPathingSearchPolicyDistract(CombatFlankingSearchData *apSearchData) : CombatPathingSearchPolicyFlank(apSearchData, nullptr) {}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract, CombatPathDestinationActor> autoRegisterCombatPathDistract;

void CombatBehaviorDistract::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spSearchData);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorDistract::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spSearchData);
    UpdateTimer.LoadGame(apLoadGameBuffer);
}

#ifdef BETAVERSION
void CombatBehaviorDistract::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif
