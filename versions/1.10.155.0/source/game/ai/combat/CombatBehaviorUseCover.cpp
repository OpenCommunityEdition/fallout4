#include "bsmain/setting.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviorusecover.h"
#include "game/ai/combat/combatbehaviorusecover.local.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatCoverChangeStanceThreatenedInvalidBonus;
extern SettingT<GameSettingCollection> fCombatCoverChangeCoverInvalidAttackFailedBonus;
extern SettingT<GameSettingCollection> fCombatCoverEnteredCoverRecentlyTime;
extern SettingT<GameSettingCollection> fCombatCoverWaitTimeShort;

CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey("CoverSearchFailedTimer");
CombatBlackboardKey<AITimer> CoverFlankRestrictionTimerKey("CoverFlankRestrictionTimer");

CombatBehaviorTreeUseCover::CombatBehaviorTreeUseCover() : CombatBehaviorTree("UseCover") {}

void CombatBehaviorTreeUseCover::Initialize() {
    CreateTree(
        AddNode("Cover Context", CreateContext<CombatBehaviorContextCover>())[
            AddNode("Find Cover Sequence", CreateObject<CombatBehaviorSequence>())[
                AddConditionalSequenceNode("Find Cover",
                    !CreateExpression<CombatBehaviorContextCover>(&CombatBehaviorContextCover::CheckAtCoverLocation),
                    CreateObject<CombatBehaviorFindCover>()),
                AddNode("Use Cover Loop", CreateObject<CombatBehaviorLoop>())[
                    AddNode("Wait Behind Cover", CreateObject<CombatBehaviorWaitBehindCover>()),
                    AddNode("Move In Cover After Wait Link", CreateLink("MoveInCover")),
                    AddConditionalSequenceNode("Wait Before Attack",
                        CreateExpression<CombatBehaviorContextCover>(&CombatBehaviorContextCover::GetTimeInCover) < fCombatCoverEnteredCoverRecentlyTime.Float(),
                        CreateObject<CombatBehaviorWaitBehindCover>(CreateExpression(GetGameSettingValue<float>, &fCombatCoverWaitTimeShort))),
                    AddValueNodeF("Cover Attack Selector",
                        CreateExpression<CombatBehaviorContextCover>(&CombatBehaviorContextCover::CalcBlindFireChance),
                        CreateObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>())[
                        AddNode("Attack From Cover", CreateObject<CombatBehaviorAttackFromCover>()),
                        AddNode("Blindfire From Cover", CreateObject<CombatBehaviorBlindFireFromCover>())
                    ],
                    AddNode("Move In Cover After Attack Link", CreateLink("MoveInCover")),
                    AddConditionalSequenceNode("Check Should Fail",
                        CreateExpression<CombatBehaviorContextCover>(&CombatBehaviorContextCover::CheckShouldFail),
                        CreateObject<CombatBehaviorForceFail>())
                ]
            ]
        ]);
}

CombatBehaviorTreeUseCover UseCoverTree;

CombatBehaviorMoveInCover::CombatBehaviorMoveInCover() : CombatBehaviorTree("MoveInCover") {
}

CombatBehaviorMoveInCover MoveInCoverTree;

float CombatBehaviorContextCover::CalcChangeStanceChance() const {
    float fchance = 0.0f;
    if (spCoverLocation && ucAttackFromCoverFailedCount <= 0) {
        fchance = CombatAIFormulas::CalcCoverChangeStanceChance();
        if (fchance > 0.0f && (bAttackLocationThreatened || bAttackLocationInvalid))
            fchance = CombatAIFormulas::Approach(fchance, 1.0f, fCombatCoverChangeStanceThreatenedInvalidBonus.uValue.f);
    }
    return fchance;
}

float CombatBehaviorContextCover::CalcChangeCoverChance() const {
    float fchance = 0.0f;
    if (spCoverLocation) {
        float fChance = CombatAIFormulas::CalcCoverChangeCoverChance();
        if (fChance > fchance && (bAttackLocationInvalid || QAttackFromCoverFailed()))
            fchance = CombatAIFormulas::Approach(fChance, 1.0f, fCombatCoverChangeCoverInvalidAttackFailedBonus.uValue.f);
        else
            fchance = fChance;
    }
    return fchance;
}

bool CombatBehaviorContextCover::CheckAtCoverLocation() const {
    return spCoverLocation != 0;
}

bool CombatBehaviorContextCover::IsSuppressing() const {
    return spSuppressiveFireBehavior && spSuppressiveFireBehavior->QValid();
}

#ifdef BETAVERSION
void CombatBehaviorContextCover::DisplayDebugText(const CombatDebugText &arDebugText) const {
    if (spCoverLocation) {
        arDebugText.Print("  ");
        spCoverLocation->DisplayDebugText(arDebugText);
    }
}
#endif

void CombatBehaviorContextCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatBehaviorContext<CombatBehaviorContextCover>::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spCoverLocation);
    CombatSharedObject::Save(apSaveGameBuffer, spSuppressiveFireBehavior);
    fEnteredCoverTimeStamp.SaveGame(apSaveGameBuffer);
    fAttackedFromCoverTimeStamp.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&ucAttackFromCoverFailedCount, sizeof(ucAttackFromCoverFailedCount), 0);
    apSaveGameBuffer->SaveData(&bAttackLocationThreatened, sizeof(bAttackLocationThreatened), 0);
    apSaveGameBuffer->SaveData(&bAttackLocationInvalid, sizeof(bAttackLocationInvalid), 0);
}

void CombatBehaviorContextCover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorContext<CombatBehaviorContextCover>::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spCoverLocation);
    CombatSharedObject::Load(apLoadGameBuffer, spSuppressiveFireBehavior);
    fEnteredCoverTimeStamp.LoadGame(apLoadGameBuffer);
    fAttackedFromCoverTimeStamp.LoadGame(apLoadGameBuffer);
    UpdateTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&ucAttackFromCoverFailedCount, sizeof(ucAttackFromCoverFailedCount));
    apLoadGameBuffer->LoadData(&bAttackLocationThreatened, sizeof(bAttackLocationThreatened));
    apLoadGameBuffer->LoadData(&bAttackLocationInvalid, sizeof(bAttackLocationInvalid));
}

AutoRegisterCombatObject<CombatFindCoverPathSpeedController> registerCombatFindCoverPathSpeedController;

void CombatBehaviorFindCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spCoverSearch);
    CombatObject::Save(apSaveGameBuffer, spCoverSearchResult);
    CombatObject::Save(apSaveGameBuffer, spCoverLocation);
    CombatSharedObject::Save(apSaveGameBuffer, spSuppressiveFireBehavior);
    CheckCoverLocationTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fSearchRadius, sizeof(fSearchRadius), 0);
}

void CombatBehaviorFindCover::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spCoverSearch);
    CombatObject::Load(apLoadGameBuffer, spCoverSearchResult);
    CombatObject::Load(apLoadGameBuffer, spCoverLocation);
    CombatSharedObject::Load(apLoadGameBuffer, spSuppressiveFireBehavior);
    CheckCoverLocationTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fSearchRadius, sizeof(fSearchRadius));
}

CombatPathingGoalPolicyFindFlankCover::CombatPathingGoalPolicyFindFlankCover(CombatCoverSearch *apCoverSearch, float afThreatHeading) : CombatPathingGoalPolicyFindCover(apCoverSearch), fThreatHeading(afThreatHeading) {}

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindFlankCover::IsGoal(const CombatNavmeshSearchNode &arNode) const {
    if (arNode.QGoalIndex() != 1) {
        if (!const_cast<CombatPathingGoalPolicyFindFlankCover *>(this)->CheckAngle(arNode.Location))
            return NONE;
    }
    return static_cast<CombatPathingGoalPolicy::RESULT>(static_cast<unsigned __int64>(const_cast<CombatPathingGoalPolicyFindFlankCover *>(this)->CombatPathingGoalPolicyFindCover::IsGoal(arNode)));
}

void CombatPathingGoalPolicyFindFlankCover::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathingGoalPolicyFindCover::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fThreatHeading, sizeof(fThreatHeading), 0);
}

void CombatPathingGoalPolicyFindFlankCover::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fThreatHeading, sizeof(fThreatHeading));
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingRequestFindFlankCover;

void CombatBehaviorCoverRush::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatSharedObject::Save(apSaveGameBuffer, spSuppressiveFireBehavior);
    CheckPathTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorCoverRush::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatSharedObject::Load(apLoadGameBuffer, spSuppressiveFireBehavior);
    CheckPathTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorCoverPairedRush::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CheckPathTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorCoverPairedRush::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CheckPathTimer.LoadGame(apLoadGameBuffer);
}

CombatChangePositionPathController::CombatChangePositionPathController(unsigned int auiDirection) : uiDirection(auiDirection) {}

void CombatChangePositionPathController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&uiDirection, 4);
}

AutoRegisterCombatObject<CombatChangePositionPathController> autoRegisterCombatChangePositionPathController;

void CombatBehaviorChangeCoverPosition::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spCoverLocation);
    CheckCoverLocationTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&uiConnectedCoverDirection, sizeof(uiConnectedCoverDirection), 0);
}

void CombatBehaviorChangeCoverPosition::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    CombatObject::Load(apLoadGameBuffer, spCoverLocation);
    CheckCoverLocationTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&uiConnectedCoverDirection, sizeof(uiConnectedCoverDirection));
}

#ifdef BETAVERSION
void CombatBehaviorChangeCoverPosition::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatBehavior::DisplayDebugText(arDebugText);
    if (spCoverLocation) {
        arDebugText.Print("  ");
        spCoverLocation->DisplayDebugText(arDebugText);
    } else {
        CombatBehaviorContextCover *pContext = CombatBehaviorContext<CombatBehaviorContextCover>::GetContext();
        if (pContext->QCoverLocation()) {
            arDebugText.Print("  ");
            pContext->QCoverLocation()->DisplayDebugText(arDebugText);
        }
    }
    spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorAttackFromCover::Exit() {
    GetContext()->SetAttackFromCoverResult(AttackTimer.IsSet());
}

void CombatBehaviorAttackFromCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    WaitTimer.SaveGame(apSaveGameBuffer);
    AttackTimer.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
}

void CombatBehaviorWaitBehindCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    WaitTimer.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController);
}

void CombatBehaviorChangeCoverDirection::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    WaitTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorChangeCoverDirection::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    WaitTimer.LoadGame(apLoadGameBuffer);
}
