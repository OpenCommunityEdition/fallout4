#include "bsmain/setting.h"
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
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatFlankingLocationGridSize;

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

namespace {

unsigned int GetLocationKey(const NiPoint3 &arLocation, unsigned int auiDirection) {
    return (static_cast<int>(1.0f / fCombatFlankingLocationGridSize.Float() * arLocation.y) & 0x3FFF) << 4 | ((static_cast<int>(1.0f / fCombatFlankingLocationGridSize.Float() * arLocation.x) << 18) & ~0x3FFFF) | (auiDirection & 0xF);
}

}  // namespace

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

void CombatPathingGoalPolicyDistract::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spSearchData);
}

void CombatPathingGoalPolicyDistract::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spSearchData);
}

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
