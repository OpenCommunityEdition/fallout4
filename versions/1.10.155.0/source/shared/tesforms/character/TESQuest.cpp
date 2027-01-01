#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "havok/common/serialize/copier/hkdeepcopier.local.h"
#include "shared/ai/tescondition.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquest.local.h"
#include "shared/tesforms/world/bgslocation.h"

SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");

FindUnloadedDataForSpecialRefVisitor::FindUnloadedDataForSpecialRefVisitor(UnloadedRefData *apOutData, unsigned int auiSearchID) : pFoundData(apOutData), uiSearchID(auiSearchID) {}

BSContainer::ForEachResult FindUnloadedDataForSpecialRefVisitor::operator()(const SpecialRefData &aData) {
    if (aData.RefData.iRefID == uiSearchID) {
        *pFoundData = aData.RefData;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

namespace {

UNLOADED_NPC_DATA::UNLOADED_NPC_DATA() : uiRefFormID(0), pNPC(0), pLocation(0), pEditorLoc(0) {}

bool CheckRefAgainstConditionsFunc::QTimedOut() const {
    return uiTimeOutID != 0;
}

bool CheckRefAgainstConditionsFunc::QContinued() const {
    return bContinued;
}

void CheckRefAgainstConditionsFunc::ClearContinued() {
    bContinued = false;
}

void CheckRefAgainstConditionsFunc::SetTimer(PeriodicUpdateTimer *apTimer) {
    pTimer = apTimer;
}

bool FindUnloadedUniqueActorForAliasVisitor::QFound() const {
    return bFound;
}

}  // namespace

void TESQuest::SetConditions(TESCondition *apCond) {
    if (apCond)
        objConditions.Copy(apCond, 0);
    else
        objConditions.ClearAllConditionItems();
}

void TESQuest::SetStoryManagerConditions(TESCondition *apCond) {
    if (apCond)
        StoryManagerConditions.Copy(apCond, 0);
    else
        StoryManagerConditions.ClearAllConditionItems();
}

namespace {

OLD_QUEST_DATA::OLD_QUEST_DATA() : ucFlags(0), ucPriority(0), fQuestDelayTime(0.0f), eQuestType(QTYPE_NONE) {}

ActorDialogueChecker::ActorDialogueChecker(TESQuest *apQuest) : pTestQuest(apQuest), bSafe(true) {}

bool ActorDialogueChecker::QSafe() const {
    return bSafe;
}

ContainsKeywordDialogueFunctor::ContainsKeywordDialogueFunctor(BGSKeyword *apKeyword, BGSDialogueBranch *apBranch) : pResult(0), pKeyword(apKeyword), pBranch(apBranch) {}

FindForceIntoFunc::FindForceIntoFunc(unsigned int auiSearchID) : bFound(false), uiSearchID(auiSearchID) {}

SetForcedIntoFunc::SetForcedIntoFunc(const TESQuest *apQuest) : pQuest(apQuest) {}

}  // namespace
