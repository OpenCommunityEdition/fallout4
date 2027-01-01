#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/iomanager.h"
#include "bssystem/bsjobs.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "havok/common/serialize/copier/hkdeepcopier.local.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquest.local.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/bgslocation.h"

namespace { void UpdateQuestJob(void *); }
namespace QuestStatus { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace TESQuestEvent { namespace { BSTEventSource<Event> &QEventSource(); } }
extern IOManager *pIOManager;
int BSsprintf(char *, unsigned __int64, const char *, ...);

namespace QuestStatus {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace QuestStatus

namespace TESQuestEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace TESQuestEvent

SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");

void TESQuest::KillSDM() {
    delete pPlayerDefaultAlias;
    pPlayerDefaultAlias = 0;
}

bool QueuedPromoteQuestTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSsprintf(apDescription, aiSize, "QueuedPromoteQuestTask for '%s' (%08X)", pQuest->GetFormEditorID(), pQuest->GetFormID());
    return true;
}

void QueuedPromoteQuestTask::Finish() {
    QueuedPromoteReferencesTask::Finish();
    pIOManager->AddPostProcessTask(this);
}

void QueuedPromoteQuestTask::PostProcess() {
    if (eState != BS_TASK_STATE_CANCELED)
        pQuest->FinishedLoadingQuestReferences();
}

FindUnloadedDataForSpecialRefVisitor::FindUnloadedDataForSpecialRefVisitor(UnloadedRefData *apOutData, unsigned int auiSearchID) :
                                                                           pFoundData(apOutData), uiSearchID(auiSearchID) {}

BSContainer::ForEachResult FindUnloadedDataForSpecialRefVisitor::operator()(const SpecialRefData &aData) {
    if (aData.RefData.iRefID == uiSearchID) {
        *pFoundData = aData.RefData;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

namespace {

UNLOADED_NPC_DATA::UNLOADED_NPC_DATA() : uiRefFormID(0), pNPC(0), pLocation(0), pEditorLoc(0) {}

BSContainer::ForEachResult FindUnloadedSpecialRefsForRefTypeVisitor::operator()(const SpecialRefData &aData) {
    if (aData.pType == pRefType && TESQuest::CanRefBeAlias(aData, bAllowDead, bAllowDisabled, bAllowReserved, bAllowDestroyed))
        pGoodDataArray->Add(aData);
    return BSContainer::Continue;
}

CheckRefAgainstConditionsFunc::CheckRefAgainstConditionsFunc() : pGoodDataArray(0), pTimer(0), pConditions(0), pTimeOutRef(0),
                                                             uiTimeOutID(0), bAllowDead(false), bAllowDisabled(false),
                                                             bAllowReserved(false), bAllowDestroyed(false), bContinued(false) {}

void CheckRefAgainstConditionsFunc::SetEvalData(const TESCondition *apConditions, const TESQuest *apQuest, bool abAllowDead,
                                                bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed) {
    pConditions = apConditions;
    bAllowDead = abAllowDead;
    bAllowDisabled = abAllowDisabled;
    bAllowReserved = abAllowReserved;
    bAllowDestroyed = abAllowDestroyed;
    uiTimeOutID = 0;
    pTimeOutRef = 0;
    bContinued = false;
    ParamData.InitFromForm(apQuest);
}

void CheckRefAgainstConditionsFunc::Clear() {
    ParamData.Clear();
    pConditions = 0;
    pTimer = 0;
    uiTimeOutID = 0;
    bAllowDead = false;
    bAllowDisabled = false;
    bAllowReserved = false;
    bAllowDestroyed = false;
    pTimeOutRef = 0;
    bContinued = false;
}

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

void TESQuest::SetEnabled(bool abEnabled) {
    if (abEnabled)
        data.usFlags |= 1;
    else
        data.usFlags &= ~0x1;
    AddChange(2);
}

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

}  // namespace

void TESQuest::AddQuestUpdateJob(BSJobs::JobList &arJobList) {
    arJobList.AddJob(UpdateQuestJob, this, 0);
}

void TESQuest::UpdateQuest() {
    StartOrEndScenes();
    RunActiveScenes();
}

unsigned int TESQuest::GetCurrentStage() {
    return usCurrentStage;
}

void TESQuest::RevertStaticData(BGSLoadGameBuffer *apLoadGameBuffer) {
    ClearPartialQuestData();
    ReleaseAllReservedForms();
    BGSScene::RevertStaticData(apLoadGameBuffer);
}

void TESQuest::PostLoadGame() {
    ClearUnneededChildData();
}

TESFile *TESQuest::GetRevertFile() const {
    return GetQuestDataFile();
}

namespace {

ActorDialogueChecker::ActorDialogueChecker(TESQuest *apQuest) : pTestQuest(apQuest), bSafe(true) {}

bool ActorDialogueChecker::QSafe() const {
    return bSafe;
}

}  // namespace

BGSStoryManagerTreeVisitor::VisitControl TESQuest::AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) {
    return aVisitor.VisitQuest(*this);
}

namespace {

ContainsKeywordDialogueFunctor::ContainsKeywordDialogueFunctor(BGSKeyword *apKeyword, BGSDialogueBranch *apBranch) : pResult(0),
                                                               pKeyword(apKeyword), pBranch(apBranch) {}

}  // namespace

BSContainer::ForEachResult TESQuest::ClearAllSaidOnceInfosFunctor::operator()(TESTopic *apTopic) {
    apTopic->ClearSaidOnceInfos();
    return BSContainer::Continue;
}

BSContainer::ForEachResult TESQuest::OnStartUpShutDownFunctor::operator()(BGSScene *apScene) {
    if (apScene && (!bActive || apScene->QStartsEnabled()))
        apScene->SetSceneActive(bActive);
    return BSContainer::Continue;
}

BSContainer::ForEachResult TESQuest::CompleteREFSceneActionFunctor::operator()(BGSScene *apScene) {
    if (apScene && apScene->QSceneActive())
        apScene->CompleteActionforRef(pRef);
    return BSContainer::Continue;
}

BSContainer::ForEachResult TESQuest::RestartSceneActionsOnForcedAliasRefFunctor::operator()(BGSScene *apScene) {
    if (apScene && apScene->QSceneActive())
        apScene->RestartActiveActionForAlias(iAliasID);
    return BSContainer::Continue;
}

float TESQuest::QCompletionXP() const {
    if (pQuestCompleteXPGlobal)
        return pQuestCompleteXPGlobal->GetValue();
    return 0.0f;
}

namespace {

FindForceIntoFunc::FindForceIntoFunc(unsigned int auiSearchID) : bFound(false), uiSearchID(auiSearchID) {}

BSContainer::ForEachResult FindForceIntoFunc::operator()(const BGSBaseAlias *apAlias) {
    if (apAlias && apAlias->QForceToAlias() == uiSearchID)
        bFound = true;
    return static_cast<BSContainer::ForEachResult>(!bFound);
}

SetForcedIntoFunc::SetForcedIntoFunc(const TESQuest *apQuest) : pQuest(apQuest) {}

}  // namespace

bool TESQuest::IsParentForm() {
    return true;
}
