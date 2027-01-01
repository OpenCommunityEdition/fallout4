#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatanimation.h"
#include "game/ai/combat/combatbehaviorchargingmovement.h"
#include "game/ai/combat/combatbehaviorchargingmovement.local.h"
#include "game/ai/combat/combatbehaviorclosemovement.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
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
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatChargingProblematicTargetIgnoreSeconds;
extern SettingT<GameSettingCollection> uiCombatChargingRepathThresholdGoDirect;
extern SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMaxTime;
extern SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMinTime;
namespace BSRandom { float Float(float, float); }
extern SettingT<GameSettingCollection> fCombatChargingLocationGridSize;
extern SettingT<GameSettingCollection> fCombatChargingChargePastRoarDelay;

CombatBlackboardFlag InitialFlourishBlackboardFlag("InitialFlourish", 2);

CombatBehaviorTreeChargingMovement::CombatBehaviorTreeChargingMovement() : CombatBehaviorTree("ChargingMovement") {}

void CombatBehaviorTreeChargingMovement::Initialize() {
    CreateTree(
        AddNode("Charging Movement Context", CreateContext<CombatBehaviorContextChargingMovement>())[
            AddNode("Charging Movement Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Action Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddRandomNode("Initial Stomp-Roar",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcInitialStompRoarChance),
                        CreateObject<CombatBehaviorSequence>())[
                        AddNode("Stomp-Roar", CreateObject<CombatBehaviorAnimate>(CombatAnimation::INTIMIDATE, 1, false)),
                        AddNode("Set Stomp Roar Flag", CreateObject<CombatBehaviorSetBlackboardFlag>(&InitialFlourishBlackboardFlag, true))
                    ],
                    AddRandomNode("Charging Close Movement (Too Long Without Hitting Target)",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcTooLongWithoutHittingChance),
                        CreateObject<CombatBehaviorSequence>())[
                        AddNode("Reset Timer",
                            ExecuteFunction(CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::ResetTooLongWithoutHittingTimer))),
                        AddNode("ChargingCloseMovement", CreateLink("ChargingCloseMovement"))
                    ],
                    AddRandomNode("Flip-Throw Nearby Dynamic Object",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcFlipVeryNearDynamicObjectChance),
                        CreateObject<CombatBehaviorFlipDynamicObject>()),
                    AddRandomNode("Flip-Throw Dynamic Object",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcFlipDynamicObjectChance),
                        CreateObject<CombatBehaviorFlipDynamicObject>()),
                    AddRandomNode("CombatBehaviorAOEAttack",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcAOEAttackChance),
                        CreateObject<CombatBehaviorAOEAttack>()),
                    AddRandomNode("Charge Past Sequence",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcAllowSprintChance),
                        CreateObject<CombatBehaviorSequence>())[
                        AddNode("Withdraw (Before Charge)", CreateObject<CombatBehaviorWithdraw>()),
                        AddRandomSequenceNode("Potential Roar (Before Charge)",
                            CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcChargePastRoarChance),
                            CreateObject<CombatBehaviorSequence>())[
                            AddNode("Reset Roar Timer",
                                ExecuteFunction(CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::SetTimeUntilChargeRoarAllowed, fCombatChargingChargePastRoarDelay.Float()))),
                            AddNode("Roar (Before Charge)", CreateObject<CombatBehaviorAnimate>(CombatAnimation::INTIMIDATE, 1, true))
                        ],
                        AddNode("Charge", CreateObject<CombatBehaviorChargePast>()),
                        AddNode("Sprint Away (After Charge)", CreateObject<CombatBehaviorSprintAway>()),
                        AddNode("Withdraw (After Charge)",
                            CreateObject<CombatBehaviorWithdraw>(CombatPath::SPEED_SPRINT, CombatPath::SPEED_RUN))
                    ],
                    AddRandomNode("Sideswipe Sequence",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcSideswipeChance),
                        CreateObject<CombatBehaviorSequence>())[
                        AddNode("Withdraw (Before Sideswipe)", CreateObject<CombatBehaviorWithdraw>()),
                        AddNode("Sideswipe", CreateObject<CombatBehaviorSideswipe>()),
                        AddNode("Sprint Away (After Sideswipe)", CreateObject<CombatBehaviorSprintAway>()),
                        AddNode("Withdraw (After Sideswipe)",
                            CreateObject<CombatBehaviorWithdraw>(CombatPath::SPEED_SPRINT, CombatPath::SPEED_RUN))
                    ],
                    AddRandomNode("Relent Sequence",
                        CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CalcRelentChance,
                            true),
                        CreateObject<CombatBehaviorSequence>())[
                        AddNode("Relent", CreateObject<CombatBehaviorWithdraw>(CombatPath::SPEED_RUN, CombatPath::SPEED_RUN, true)),
                        AddNode("Roar (After Relent)", CreateObject<CombatBehaviorAnimate>(CombatAnimation::INTIMIDATE, 0, true))
                    ],
                    AddValueNode("Charging Close Movement Link", 1, CreateLink("ChargingCloseMovement"))
                ]
            ]
        ]);
}

CombatBehaviorTreeChargingMovement ChargingMovementTree;

CombatBehaviorTreeChargingCloseMovement::CombatBehaviorTreeChargingCloseMovement() : CombatBehaviorTree("ChargingCloseMovement") {}

void CombatBehaviorTreeChargingCloseMovement::Initialize() {
    CreateTree(
        AddNode("Action Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
            AddNode("Charging Movement Dynamic Selector", CreateObject<CombatBehaviorDynamicSelector<ConditionalChildSelector>>(1.0f))[
                AddValueNode("Abort Dynamic Movement to Flip-Throw Nearby Dynamic Object",
                    CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CheckShouldFlipThrow,
                        true),
                    CreateObject<CombatBehaviorForceFail>()),
                AddValueNode("Disengage From Standard Close Actions; Return to Charging Actions",
                    CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::CheckDisengage),
                    CreateObject<CombatBehaviorSequence>())[
                    AddNode("Reset Timer",
                        ExecuteFunction(CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextChargingMovement::ResetDisengageTimer))),
                    AddNode("Return to charging actions", CreateObject<CombatBehaviorForceFail>())
                ],
                AddValueNode("Out of Range Movement Selector",
                    CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextCloseMovement::CheckOutOfRange),
                    CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddNode("Sprint Back Into Range", CreateObject<CombatBehaviorChargePast>(true)),
                    AddNode("Advance", CreateObject<CombatBehaviorAdvance>()),
                    AddNode("Surround", CreateObject<CombatBehaviorSurround>()),
                    AddNode("Charging Movement Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                ],
                AddValueNode("Out of Position Movement Selector",
                    CreateExpression<CombatBehaviorContextChargingMovement>(&CombatBehaviorContextCloseMovement::CheckOutOfPosition),
                    CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddNode("Reposition", CreateObject<CombatBehaviorReposition>()),
                    AddNode("Surround", CreateObject<CombatBehaviorSurround>()),
                    AddNode("Charging Movement Idle", CreateObject<CombatBehaviorIdle>(0.25f))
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
                    AddRandomNode("Backoff", CreateExpression(CombatAIFormulas::CalcBackoffChance), CreateObject<CombatBehaviorBackoff>()),
                    AddNode("Charging Movement Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                ]
            ]
        ]);
}

CombatBehaviorTreeChargingCloseMovement ChargingCloseMovementTree;

namespace {

float RandomFlipThrowRechargeTime() {
    return BSRandom::Float(fCombatChargingFlipThrowRechargeMinTime.Float(), fCombatChargingFlipThrowRechargeMaxTime.Float());
}

}  // namespace

CombatProblematicTargets::Target::Target(BSPointerHandle<TESObjectREFR> ahTarget) : hTarget(ahTarget), TimeStamp(fCombatChargingProblematicTargetIgnoreSeconds.Float()) {}

void CombatProblematicTargets::Target::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    TimeStamp.SaveGame(apSaveGameBuffer);
}

void CombatProblematicTargets::Target::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hTarget);
    TimeStamp.LoadGame(apLoadGameBuffer);
}

float CombatBehaviorContextChargingMovement::CalcFlipVeryNearDynamicObjectChance() {
    if (CheckShouldFlipThrow(true))
        return 1.0f;
    return 0.0f;
}

void CombatBehaviorContextChargingMovement::SetChargeTargetLocation(CombatTargetLocation *apChargeTargetLocation) {
    spChargeTargetLocation = apChargeTargetLocation;
}

bool CombatBehaviorContextChargingMovement::QCanStartSideswipe() const {
    return AllowSideswipe.RemainingTime() <= 0.0f && const_cast<CombatBehaviorContextChargingMovement *>(this)->QCanSideswipe();
}

void CombatBehaviorContextChargingMovement::ResetTooLongWithoutHittingTimer() {
    fTimeNearTargetWithoutHitting = 0.0f;
}

void CombatBehaviorContextChargingMovement::SetMoveTarget(Actor *apTarget) {
    hMoveTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apTarget);
}

void CombatBehaviorContextChargingMovement::AddProblematicFlipThrowTarget(BSPointerHandle<TESObjectREFR> ahRef) {
    BSPointerHandle<TESObjectREFR> copy = ahRef;
    ProblematicFlipThrowTargets.Add(*reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&copy),
        fCombatChargingProblematicTargetIgnoreSeconds.uValue.f);
    bKeepTryingToFlipThrow = false;
}

bool CombatBehaviorContextChargingMovement::IsFlipThrowTargetProblematic(BSPointerHandle<TESObjectREFR> ahRef) const {
    BSPointerHandle<TESObjectREFR> copy = ahRef;
    return ProblematicFlipThrowTargets.QContains(*reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&copy));
}

void CombatBehaviorContextChargingMovement::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContextCloseMovement::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spChargeTargetLocation);
    CombatObject::Save(apSaveGameBuffer, spPriorityTarget);
    AllowFlipDynamicObject.SaveGame(apSaveGameBuffer);
    AllowRecheckNearDynamicObject.SaveGame(apSaveGameBuffer);
    AllowAOEAttack.SaveGame(apSaveGameBuffer);
    AllowSideswipe.SaveGame(apSaveGameBuffer);
    AllowChargeRoar.SaveGame(apSaveGameBuffer);
    AllowDisengage.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hDynamicObjectThatTargetIsNear, 0);
    apSaveGameBuffer->SaveData(&fTimeNearTargetWithoutHitting, sizeof(fTimeNearTargetWithoutHitting), 0);
    apSaveGameBuffer->SaveData(&fTimeInCloseProximityToTarget, sizeof(fTimeInCloseProximityToTarget), 0);
    apSaveGameBuffer->SaveData(&bKeepTryingToFlipThrow, sizeof(bKeepTryingToFlipThrow), 0);
    apSaveGameBuffer->SaveFormID(hMoveTarget, 0);
    ProblematicFlipThrowTargets.SaveGame(apSaveGameBuffer);
}

CombatChargingSearchData::CombatChargingSearchData() {}

const NiPoint3 &CombatChargingSearchData::QGoalLocation() const {
    return GoalLocation;
}

const NiPoint3 &CombatChargingSearchData::QStartDirection() const {
    return StartDirection;
}

float CombatChargingSearchData::QStartAngle() const {
    return fStartAngle;
}

float CombatChargingSearchData::QGoalAngle() const {
    return fGoalAngle;
}

float CombatChargingSearchData::QChargeDistance() const {
    return fChargeDistance;
}

float CombatChargingSearchData::QRange() const {
    return fRange;
}

unsigned int CombatChargingSearchData::QDirection() const {
    return uiDirection;
}

void CombatChargingSearchData::SetDirection(unsigned int auiDirection) {
    uiDirection = auiDirection;
}

float CombatChargingSearchData::QCurrentAngle() const {
    return fCurrentAngle;
}

void CombatChargingSearchData::SetCurrentAngle(float afValue) {
    fCurrentAngle = afValue;
}

bool CombatChargingSearchData::QConsiderDirectPath() const {
    return bConsiderDirectPath;
}

const NiPoint3 &CombatChargingSearchData::QChosenLocation() const {
    return ChosenLocation;
}

void CombatChargingSearchData::SetChosenLocation(const NiPoint3 &arLocation) {
    ChosenLocation = arLocation;
}

bool CombatChargingSearchData::QIsSideChosen() const {
    return bIsSideChosen;
}

bool CombatChargingSearchData::QSidePreference() const {
    return bSidePreference;
}

void CombatChargingSearchData::SetSidePreference(bool abSide) {
    bIsSideChosen = true;
    bSidePreference = abSide;
}

AutoRegisterCombatObject<CombatChargingSearchData> registerCombatChargingSearchData;

void CombatChargingSearchData::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&StartLocation, sizeof(StartLocation), 0);
    apSaveGameBuffer->SaveData(&GoalLocation, sizeof(GoalLocation), 0);
    apSaveGameBuffer->SaveData(&StartDirection, sizeof(StartDirection), 0);
    apSaveGameBuffer->SaveData(&ChosenLocation, sizeof(ChosenLocation), 0);
    apSaveGameBuffer->SaveData(&fStartAngle, sizeof(fStartAngle), 0);
    apSaveGameBuffer->SaveData(&fGoalAngle, sizeof(fGoalAngle), 0);
    apSaveGameBuffer->SaveData(&fCurrentAngle, sizeof(fCurrentAngle), 0);
    apSaveGameBuffer->SaveData(&fStartDistance, sizeof(fStartDistance), 0);
    apSaveGameBuffer->SaveData(&fChargeDistance, sizeof(fChargeDistance), 0);
    apSaveGameBuffer->SaveData(&fRange, sizeof(fRange), 0);
    apSaveGameBuffer->SaveData(&uiDirection, sizeof(uiDirection), 0);
    apSaveGameBuffer->SaveData(&bConsiderDirectPath, sizeof(bConsiderDirectPath), 0);
    apSaveGameBuffer->SaveData(&bIsSideChosen, sizeof(bIsSideChosen), 0);
    apSaveGameBuffer->SaveData(&bSidePreference, sizeof(bSidePreference), 0);
}

void CombatChargingSearchData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&StartLocation, sizeof(StartLocation));
    apLoadGameBuffer->LoadData(&GoalLocation, sizeof(GoalLocation));
    apLoadGameBuffer->LoadData(&StartDirection, sizeof(StartDirection));
    apLoadGameBuffer->LoadData(&ChosenLocation, sizeof(ChosenLocation));
    apLoadGameBuffer->LoadData(&fStartAngle, sizeof(fStartAngle));
    apLoadGameBuffer->LoadData(&fGoalAngle, sizeof(fGoalAngle));
    apLoadGameBuffer->LoadData(&fCurrentAngle, sizeof(fCurrentAngle));
    apLoadGameBuffer->LoadData(&fStartDistance, sizeof(fStartDistance));
    apLoadGameBuffer->LoadData(&fChargeDistance, sizeof(fChargeDistance));
    apLoadGameBuffer->LoadData(&fRange, sizeof(fRange));
    apLoadGameBuffer->LoadData(&uiDirection, sizeof(uiDirection));
    apLoadGameBuffer->LoadData(&bConsiderDirectPath, sizeof(bConsiderDirectPath));
    apLoadGameBuffer->LoadData(&bIsSideChosen, sizeof(bIsSideChosen));
    apLoadGameBuffer->LoadData(&bSidePreference, sizeof(bSidePreference));
}

CombatPathingGoalPolicyCharge::CombatPathingGoalPolicyCharge(CombatChargingSearchData *apSearchData, CombatTargetLocationSearch *apTargetLocationSearch) :
    CombatPathingGoalPolicyFindTargetLocation(apTargetLocationSearch),
    spSearchData(apSearchData) {
}

void CombatPathingGoalPolicyCharge::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathingGoalPolicyFindTargetLocation::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spSearchData);
}

void CombatPathingGoalPolicyCharge::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spSearchData);
}

CombatPathingSearchPolicyCharge::CombatPathingSearchPolicyCharge(CombatChargingSearchData *apSearchData, CombatTargetLocationSearch *apTargetLocationSearch) :
    spTargetLocationSearch(apTargetLocationSearch),
    spSearchData(apSearchData) {
}

namespace {

unsigned int GetLocationKey(const NiPoint3 &arLocation, unsigned int auiDirection) {
    return (static_cast<int>(1.0f / fCombatChargingLocationGridSize.Float() * arLocation.y) & 0x3FFF) << 4 | ((static_cast<int>(1.0f / fCombatChargingLocationGridSize.Float() * arLocation.x) << 18) & ~0x3FFFF) | (auiDirection & 0xF);
}

}  // namespace

void CombatPathingSearchPolicyCharge::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathingSearchPolicyStandard::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spTargetLocationSearch);
    CombatObject::Save(apSaveGameBuffer, spSearchData);
}

void CombatPathingSearchPolicyCharge::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingSearchPolicyStandard::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
    CombatObject::Load(apLoadGameBuffer, spSearchData);
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge, CombatPathDestinationActor> autoRegisterCombatPathCharge;

void CombatBehaviorSideswipe::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    CombatObject::Save(apSaveGameBuffer, spTargetLocationSearch);
    CombatObject::Save(apSaveGameBuffer, spTargetLocationSearchResult);
    CombatObject::Save(apSaveGameBuffer, spSearchData);
    apSaveGameBuffer->SaveData(&uiConsecutiveSideswipePathFailures, sizeof(uiConsecutiveSideswipePathFailures), 0);
}

void CombatBehaviorSideswipe::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearch);
    CombatObject::Load(apLoadGameBuffer, spTargetLocationSearchResult);
    CombatObject::Load(apLoadGameBuffer, spSearchData);
    apLoadGameBuffer->LoadData(&uiConsecutiveSideswipePathFailures, sizeof(uiConsecutiveSideswipePathFailures));
}

bool CombatBehaviorSideswipe::QConsiderDirectPath() const {
    return uiConsecutiveSideswipePathFailures > uiCombatChargingRepathThresholdGoDirect.UInt();
}

CombatPathingSearchPolicyWithdraw::CombatPathingSearchPolicyWithdraw(float afDirection) : fGoalDirection(afDirection) {
    pSearch = 0;
    pRequest = 0;
    bCanFloat = false;
}

void CombatPathingSearchPolicyWithdraw::operator=(const CombatPathingSearchPolicyWithdraw &arPolicy) {
    CombatPathingSearchPolicyStandard::operator=(arPolicy);
    fGoalDirection = arPolicy.fGoalDirection;
}

void CombatPathingSearchPolicyWithdraw::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathingSearchPolicyStandard::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fGoalDirection, sizeof(fGoalDirection), 0);
}

void CombatPathingSearchPolicyWithdraw::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingSearchPolicyStandard::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fGoalDirection, sizeof(fGoalDirection));
}

CombatPathingGoalPolicyWithdraw::CombatPathingGoalPolicyWithdraw(float afChargeDistance) {
    pSearch = 0;
    StartLocation = NiPoint3::ZERO;
    fChargeDistance = afChargeDistance;
}

bool CombatPathingGoalPolicyWithdraw::GetGoalLocation(NiPoint3 &) {
    return false;
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw, CombatPathDestinationLocation> autoRegisterCombatPathingGoalPolicyWithdraw;

void CombatPathingGoalPolicyWithdraw::Setup(CombatNavmeshSearch *apSearch) {
    CombatPathingGoalPolicy::Setup(apSearch);
    StartLocation = apSearch->QRequest()->QStart().QLocation().GetLocation();
    GoalLocation = apSearch->QRequest()->GetDestination().GetLocation();
    apSearch->QBuilder().QPath()->SetRequestGoalUnused(true);
}

void CombatPathingGoalPolicyWithdraw::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&StartLocation, sizeof(StartLocation), 0);
    apSaveGameBuffer->SaveData(&GoalLocation, sizeof(GoalLocation), 0);
    apSaveGameBuffer->SaveData(&fChargeDistance, sizeof(fChargeDistance), 0);
}

void CombatPathingGoalPolicyWithdraw::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&StartLocation, sizeof(StartLocation));
    apLoadGameBuffer->LoadData(&GoalLocation, sizeof(GoalLocation));
    apLoadGameBuffer->LoadData(&fChargeDistance, sizeof(fChargeDistance));
}

void CombatBehaviorWithdraw::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    CombatObject::Save(apSaveGameBuffer, spDisableActionController);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    apSaveGameBuffer->SaveDataEndian(&eGoalSpeed, sizeof(eGoalSpeed), sizeof(eGoalSpeed), 0);
    apSaveGameBuffer->SaveData(&bRelentMode, sizeof(bRelentMode), 0);
}

void CombatBehaviorWithdraw::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spDisableActionController);
    apLoadGameBuffer->LoadDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed));
    apLoadGameBuffer->LoadDataEndian(&eGoalSpeed, sizeof(eGoalSpeed), sizeof(eGoalSpeed));
    apLoadGameBuffer->LoadData(&bRelentMode, sizeof(bRelentMode));
}

#ifdef BETAVERSION
void CombatBehaviorWithdraw::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorSprintAway::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorSprintAway::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spAimController);
}

void CombatBehaviorAnimate::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spDisableActionController);
    CombatObject::Save(apSaveGameBuffer, spPath);
    fAnimTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eAnimation, sizeof(eAnimation), sizeof(eAnimation), 0);
    apSaveGameBuffer->SaveData(&bTurnTowardTarget, sizeof(bTurnTowardTarget), 0);
}

void CombatBehaviorAnimate::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spDisableActionController);
    CombatObject::Load(apLoadGameBuffer, spPath);
    fAnimTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&eAnimation, sizeof(eAnimation), sizeof(eAnimation));
    apLoadGameBuffer->LoadData(&bTurnTowardTarget, sizeof(bTurnTowardTarget));
}

void CombatBehaviorAOEAttack::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spAimController);
    CombatObject::Save(apSaveGameBuffer, spPath);
    fAOEAttackTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorAOEAttack::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spAimController);
    CombatObject::Load(apLoadGameBuffer, spPath);
    fAOEAttackTimer.LoadGame(apLoadGameBuffer);
}
