#include "bsmain/setting.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviorusecover.h"
#include "game/ai/combat/combatbehaviorusecover.local.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatCoverChangeStanceThreatenedInvalidBonus;
extern SettingT<GameSettingCollection> fCombatCoverChangeCoverInvalidAttackFailedBonus;

CombatBehaviorTreeUseCover::CombatBehaviorTreeUseCover() : CombatBehaviorTree("UseCover") {
}

CombatBehaviorMoveInCover::CombatBehaviorMoveInCover() : CombatBehaviorTree("MoveInCover") {
}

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

void CombatBehaviorContextCover::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    const_cast<CombatBehaviorContextCover *>(this)->CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spCoverLocation);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spSuppressiveFireBehavior);
    fEnteredCoverTimeStamp.SaveGame(apSaveGameBuffer);
    fAttackedFromCoverTimeStamp.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&ucAttackFromCoverFailedCount, 1, 0);
    apSaveGameBuffer->SaveData(&bAttackLocationThreatened, 1, 0);
    apSaveGameBuffer->SaveData(&bAttackLocationInvalid, 1, 0);
}

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindFlankCover::IsGoal(const CombatNavmeshSearchNode &arNode) const {
    if (arNode.QGoalIndex() != 1) {
        if (!const_cast<CombatPathingGoalPolicyFindFlankCover *>(this)->CheckAngle(arNode.Location))
            return NONE;
    }
    return static_cast<CombatPathingGoalPolicy::RESULT>(static_cast<unsigned __int64>(const_cast<CombatPathingGoalPolicyFindFlankCover *>(this)->CombatPathingGoalPolicyFindCover::IsGoal(arNode)));
}

void CombatPathingGoalPolicyFindFlankCover::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fThreatHeading, 4);
}

void CombatBehaviorCoverRush::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer,
        spSuppressiveFireBehavior);
    CheckPathTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorCoverPairedRush::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CheckPathTimer.SaveGame(apSaveGameBuffer);
}

void CombatChangePositionPathController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&uiDirection, 4);
}

void CombatBehaviorChangeCoverPosition::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spCoverLocation);
    CheckCoverLocationTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&uiConnectedCoverDirection, 4, 0);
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
