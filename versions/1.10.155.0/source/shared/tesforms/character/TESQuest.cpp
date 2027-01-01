#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/iomanager.h"
#include "bsmenu/ui.h"
#include "bssystem/bsjobs.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/dialogue/dialogueitem.h"
#include "game/misc/calendar.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "havok/common/serialize/copier/hkdeepcopier.local.h"
#include "shared/ai/tescondition.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquest.local.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bsmain/xinisetting.h"
#endif

namespace TESAudio { bool QRadioCategoryPaused(); }
namespace QuestStatus { namespace { BSTEventSource<QuestStatus::Event> &QEventSource(); } }
extern BGSSaveLoadGame *pSaveLoadGame;
extern BSPointerHandle<Actor> hPlayer;
namespace { void UpdateQuestJob(void *); }
namespace QuestStatus { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace TESQuestEvent { namespace { BSTEventSource<Event> &QEventSource(); } }
extern IOManager *pIOManager;
int BSsprintf(char *, unsigned __int64, const char *, ...);

#ifdef BETAVERSION
SettingT<INISettingCollection> bQuestSWFLog("bQuestSWFLog:Interface", false);
#endif

BGSDefaultObject HelloTopicSubtypeKeyword_DO("HelloTopicSubtypeKeyword_DO", 4,
    "Keyword indicating infos should be extracted from the hello topic.");

BGSDefaultObject IdleSubtypeKeyword_DO("IdleSubtypeKeyword_DO", 4, "Keyword indicating infos should be extracted from the idle topic.");

namespace QuestStatus {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfQuestStatus(const TESQuest *apQuest, Status aeStatus) {
    if (!apQuest)
        return;
    Event kEvent(apQuest, aeStatus);
    QEventSource().Notify(kEvent);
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

#ifdef BETAVERSION
SettingT<INISettingCollection> bWarnOnFillAliasFailure_G("bWarnOnFillAliasFailure:General", false);

SettingT<INISettingCollection> bTrackAliasReservation_G("bTrackAliasReservation:General", false);

SettingT<INISettingCollection> bShowEventHandlingOutput("bShowEventHandlingOutput:General", false);
#endif

namespace {

BSReadWriteLock AliasAccessLock;

}  // namespace

const QUEST_DATA &QUEST_DATA::operator=(const QUEST_DATA_PERSIST &arThat) {
    usFlags = arThat.usFlags;
    ucPriority = arThat.ucPriority;
    fQuestDelayTime = arThat.fQuestDelayTime;
    ucQuestType = arThat.eQuestType;
    return *this;
}

void TESQuest::KillSDM() {
    delete pPlayerDefaultAlias;
    pPlayerDefaultAlias = 0;
}

unsigned int TESQuest::GetAliasIndex(unsigned int auiAliasID) const {
    unsigned int uiresult = 0xFFFFFFFF;
    if (auiAliasID != 0xFFFFFFFF) {
        unsigned int uichain = AliasesTable.GetFirst(auiAliasID);
        if (BSTSmallIndexScatterTableUtil::QValidIndex(uichain)) {
            if ((&pAliasesA.GetFirst())[uichain >> 16]->QID() == auiAliasID) {
                uiresult = uichain >> 16;
            } else if (BSTSmallIndexScatterTableUtil::QValidNext(uichain)) {
                do {
                    uichain = AliasesTable.GetNext(uichain);
                    if ((&pAliasesA.GetFirst())[uichain >> 16]->QID() == auiAliasID)
                        uiresult = uichain >> 16;
                } while (uiresult == 0xFFFFFFFF && BSTSmallIndexScatterTableUtil::QValidNext(uichain));
            }
        }
    }
    return uiresult;
}

BSPointerHandle<TESObjectREFR> TESQuest::GetAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex) const {
    return hAliasedHandlesA[auiAliasIndex].QSize() > auiIndex ? hAliasedHandlesA[auiAliasIndex][auiIndex] : BSUntypedPointerHandle<21, 5>::hNull;
}

void TESQuest::RemoveAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex) {
    hAliasedHandlesA[auiAliasIndex].Remove(auiIndex, 1);
    --uiTotalRefsAliased;
}

bool TESQuest::RemoveAliasedRefAtIfExist(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR> ahRef) {
    BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1> *pArray = &hAliasedHandlesA.GetFirst();
    bool bresult = RemoveFirstEqual<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>, BSTSmallArrayHeapAllocator<4>,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>>(pArray[auiAliasIndex], ahRef);
    uiTotalRefsAliased -= bresult;
    return bresult;
}

void TESQuest::AddAliasedRefAt(unsigned int auiAliasIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    hAliasedHandlesA[auiAliasIndex].Add(ahRef);
    ++uiTotalRefsAliased;
}

void TESQuest::ReplaceAliasedRefAt(unsigned int auiAliasIndex, unsigned int auiIndex, BSPointerHandle<TESObjectREFR> ahRef) {
    hAliasedHandlesA[auiAliasIndex][auiIndex] = ahRef;
}

void TESQuest::InitSearchTables() {
    StageTable.InitFrom(m_listStages, m_listStages.QSize());
    ObjectiveTable.InitFrom(m_listObjectives, m_listObjectives.QSize());
    AliasesTable.InitFrom(pAliasesA, pAliasesA.QSize());
    hAliasedHandlesA.SetSize(pAliasesA.QSize());
}

BGSBaseAlias *TESQuest::GetAlias(unsigned int aiAliasID) const {
    if (aiAliasID == 0xFFFFFFFE)
        return pPlayerDefaultAlias;
    unsigned int uiAliasIndex = GetAliasIndex(aiAliasID);
    if (uiAliasIndex != 0xFFFFFFFF)
        return pAliasesA[uiAliasIndex];
    return 0;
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

BSTArray<SharedConditionCache *, BSTArrayHeapAllocator> ConditionCacheA;

}  // namespace

void TESQuest::ClearAliasFromRef(const BGSRefAlias &arAlias, TESObjectREFR &arRef) {
    BGSScene *pscene = arRef.GetCurrentScene();
    if (pscene && pscene->QParentQuest() == this && pscene->GetReferencesSceneID(&arRef) == arAlias.QID())
        arRef.SetCurrentScene(nullptr);

    BSPointerHandle<TESObjectREFR> href = arRef.GetHandle();
    arAlias.RemoveFromRef(href);
    if (arAlias.QReservesForm()) {
        unsigned int uicount = 0;
        if (ReservedFormMap.GetAt(arRef.GetFormID(), uicount) && uicount) {
            --uicount;
            if (uicount)
                ReservedFormMap.SetAt(arRef.GetFormID(), uicount);
            else
                ReservedFormMap.Remove(arRef.GetFormID());
        } else {
            BSWARNING(WARN_QUESTS, "Alias '%s' (%u) on quest '%s' (%08X) is clearing form '%s' (%08X). FORCED", arAlias.QName(),
                      arAlias.QID(), GetFormEditorID(), GetFormID(), arRef.GetFormEditorID(), arRef.GetFormID());
        }
    }

    bool bfound = false;
    ForEachAliasedRef([&bfound, href, &arAlias](unsigned int auiID, BSPointerHandle<TESObjectREFR> ahRef) -> BSContainer::ForEachResult {
        if (auiID != arAlias.QID())
            bfound = href == ahRef;
        return bfound ? BSContainer::Stop : BSContainer::Continue;
    });
    if (!bfound) {
        unsigned int uiindex = Find(PromotedRefsArray, href);
        if (uiindex != 0xFFFFFFFF)
            PromotedRefsArray.Remove(uiindex);
        BGSDynamicPersistenceManager::QInstance().DemoteReference(&arRef, this, false);
    }
}

unsigned int TESQuest::GetRefCollectionCount(const BGSRefCollectionAlias &arAlias) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(AliasAccessLock);
    unsigned int uiAliasIndex = GetAliasIndex(arAlias);
    return uiAliasIndex == 0xFFFFFFFF ? 0 : hAliasedHandlesA[uiAliasIndex].QSize();
}

bool TESQuest::CanLocBeAlias(BGSLocation *apLoc, bool abAllowReserved, bool abAllowCleared) {
    if (apLoc) {
        if ((!abAllowReserved && IsFormReserved(apLoc->GetFormID())) || (!abAllowCleared
            && apLoc->CheckLocationCleared(Calendar::QInstance().GetHoursPassed(), false)))
            return false;
    }
    return true;
}

bool TESQuest::CheckIsRefAlreadyAliased(unsigned int auiFormID) const {
    bool bretval = false;
    ForEachAliasedRef([&bretval, auiFormID](unsigned int, BSPointerHandle<TESObjectREFR> ahRef) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
        if (spref && spref->GetFormID() == auiFormID)
            bretval = true;
        return bretval ? BSContainer::Stop : BSContainer::Continue;
    });
    return bretval;
}

bool TESQuest::CheckIsLocAlreadyAliased(BGSLocation *apLoc) const {
    bool bretval = false;
    BSTHashMap<unsigned int, BGSLocation *>::ConstIterator iter = pAliasedLocMap.begin();
    BSTHashMap<unsigned int, BGSLocation *>::ConstIterator end = pAliasedLocMap.end();
    while (iter != end && !bretval) {
        BGSLocation *ploc = nullptr;
        pAliasedLocMap.GetValue(iter, ploc);
        ++iter;
        if (ploc && ploc == apLoc)
            bretval = true;
    }
    return bretval;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESQuest::GetAliasTestCharacterHandle() {
    if (hAliasTestCharacter == BSUntypedPointerHandle<21, 5>::hNull) {
        GetAliasTestCharacter();
        return hAliasTestCharacter;
    }
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(hAliasTestCharacter);
}

void TESQuest::DestroyAliasTestCharacter() {
    if (pAliasTestCharacter) {
        pAliasTestCharacter = 0;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(hAliasTestCharacter);
        hAliasTestCharacter = BSUntypedPointerHandle<21, 5>::hNull;
    }
    if (pLocationsTestCharacter) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pLocationsTestCharacter->GetHandle());
        pLocationsTestCharacter = 0;
    }
}

namespace {

UNLOADED_NPC_DATA::UNLOADED_NPC_DATA() : uiRefFormID(0), pNPC(0), pLocation(0), pEditorLoc(0) {}

FindUnloadedSpecialRefsForRefTypeVisitor::FindUnloadedSpecialRefsForRefTypeVisitor(BSTArray<SpecialRefData> *apOutDataArray,
                                                                                   BGSRefAlias *apAlias)
    : pGoodDataArray(apOutDataArray), pRefType(apAlias->QForcedRefType()), pAlias(apAlias), bAllowDead(apAlias->QAllowDead()),
      bAllowDisabled(apAlias->QAllowDisabled()), bAllowReserved(apAlias->QAllowReserved()), bAllowDestroyed(apAlias->QAllowDestroyed()) {}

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

BSContainer::ForEachResult CheckRefAgainstConditionsFunc::operator()(BGSKeyword *apKeyword, TESObjectREFR *apREFR) const {
    return (*this)(apREFR);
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

void CheckRefAgainstConditionsFunc::SetOutputArray(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                                                   BSTArrayHeapAllocator> *apOutArray) {
    pGoodDataArray = apOutArray;
}

FindUnloadedUniqueActorForAliasVisitor::FindUnloadedUniqueActorForAliasVisitor(UNLOADED_NPC_DATA *apOutData, BGSRefAlias *apAlias)
    : pOutData(apOutData), pAlias(apAlias), bFound(false) {}

bool FindUnloadedUniqueActorForAliasVisitor::QFound() const {
    return bFound;
}

LocationUnloadedUniqueActorFunctor::LocationUnloadedUniqueActorFunctor(FindUnloadedUniqueActorForAliasVisitor &arFunc)
    : rFunc(arFunc), pLoc(nullptr) {}

CheckUnloadedRefsFunctor::CheckUnloadedRefsFunctor(FindRefConditionalStateData &arStateData, BGSRefAlias *apAlias, const TESQuest *apQuest,
                                                   PeriodicUpdateTimer *apTimer)
    : rStateData(arStateData), pAlias(apAlias), pQuest(apQuest), pTimer(apTimer) {}

}  // namespace

unsigned int TESQuest::GetFormIDAliasID(unsigned int aiFormID) const {
    unsigned int uiresult = 0xFFFFFFFF;
    TESForm *pform = TESForm::GetFormByNumericID(aiFormID);
    if (pform && (pform->GetFormType() == REFR_ID || pform->GetFormType() == ACHR_ID)) {
        BSPointerHandle<TESObjectREFR> hfind = static_cast<TESObjectREFR *>(pform)->GetHandle();
        ForEachAliasedRef([&uiresult, &hfind](unsigned int auiID, BSPointerHandle<TESObjectREFR> ahRef) -> BSContainer::ForEachResult {
            if (ahRef == hfind) {
                uiresult = auiID;
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        });
    }
    return uiresult;
}

void TESQuest::AddObjectiveSorted(BGSQuestObjective *apObjective) {
    SortedInsert(m_listObjectives, apObjective, [](const BGSQuestObjective *apLhs, const BGSQuestObjective *apRhs) -> int {
        int ireturn = 0;
        if (apLhs && apRhs) {
            if (apLhs->QIndex() < apRhs->QIndex())
                ireturn = -1;
            else if (apLhs->QIndex() > apRhs->QIndex())
                ireturn = 1;
        }
        return ireturn;
    });
    apObjective->SetOwner(this);
}

void TESQuest::SetAllObjectivesComplete() {
    BGSQuestObjective **object = m_listObjectives.QEmpty() ? 0 : &m_listObjectives.GetFirst();
    for (void *last = m_listObjectives.QEmpty() ? 0 : &(&m_listObjectives.GetFirst())[m_listObjectives.QSize()]; object != last; ++object)
        (*object)->SetState(static_cast<QUEST_OBJECTIVE_STATE>((*object)->GetDisplayed() ? 3 : 2));
}

void TESQuest::AddScene(BGSScene *apScene) {
    AutoMemContext tempMemContext(MC_GAME_QUESTS, false, __FILE__, __LINE__);
    apScene->SetParentQuest(this);
    AddUnique(ScenesA, *reinterpret_cast<BGSScene *const *>(&apScene));
    data.usFlags |= 32768;
}

void TESQuest::SetEnabled(bool abEnabled) {
    if (abEnabled)
        data.usFlags |= 1;
    else
        data.usFlags &= ~1;
    AddChange(2);
}

void TESQuest::SetWantDormant(bool abVal) {
    if (abVal != QWantDormant()) {
        if (abVal) {
            data.usFlags |= 0x4000;
            BGSStoryTeller::QInstance().HandleGoDormant(*this);
        } else {
            if (QEnabled()) {
                LoadAllChildData();
                BGSStoryTeller::QInstance().AddQuestToTopicArrays(*this);
            }
            data.usFlags &= ~0x4000;
        }
        AddChange(2);
    }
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

#ifndef BETAVERSION
void TESQuest::InitItemImpl() {
    AutoMemContext tempMemContext(MC_GAME_QUESTS, true, "..\\Shared\\TESForms\\Character\\TESQuest.cpp", 4652);
    if (!GetInitialized()) {
        if (pSaveLoadGame->GetSaveGameLoading())
            InitSearchTables();

        if (uiEventID != 0xFFFFFFFF) {
            unsigned int uiindex = BGSStoryEventManager::QInstance().GetEventIndex(uiEventID);
            if (uiindex == 0xFFFFFFFF) {
                BSWARNING(WARN_QUESTS, "Invalid event %08X for quest '%s' (%08X)", uiEventID, GetFormEditorID(), GetFormID());
                uiEventID = 0xFFFFFFFF;
            } else {
                uiEventID = uiindex;
            }
            if (QEnabled()) {
                BSWARNING(WARN_QUESTS, "Clearing invalid 'Starts Enabled' flag on event scoped quest '%s' (%08X).", GetFormEditorID(),
                          GetFormID());
                SetEnabled(false);
            }
        }

        unsigned int icount = pAliasesA.QSize();
        for (unsigned int i = 0; i < icount; ++i) {
            if (pAliasesA[i])
                pAliasesA[i]->InitItem(this);
        }
        UpdateAliasForcedFromFlags();

        if (pTextGlobalA) {
            unsigned int uicount = pTextGlobalA->QSize();
            for (unsigned int i = 0; i < uicount; ++i) {
                unsigned int uiglobid = *reinterpret_cast<unsigned int *>(&(*pTextGlobalA)[i]);
                if (uiglobid) {
                    AddCompileIndex(uiglobid, GetFile(-1));
                    TESForm *pform = GetFormByNumericID(uiglobid);
                    if (pform && pform->GetFormType() == GLOB_ID) {
                        (*pTextGlobalA)[i] = static_cast<TESGlobal *>(pform);
                    } else {
                        BSWARNING(WARN_QUESTS, "Could not find text global (%08X) for quest '%s' (%08X)", uiglobid, GetFormEditorID(),
                                  GetFormID());
                        pTextGlobalA->Remove(i);
                        --i;
                        --uicount;
                    }
                }
            }
            if (pTextGlobalA->QEmpty()) {
                delete pTextGlobalA;
                pTextGlobalA = nullptr;
            }
        }

#ifdef BETAVERSION
        CheckAliasDependencies();
        unsigned int uiwarn = BGSMessageHandler::QWarningCount();
#endif
        QConditions()->InitItem(this);
#ifdef BETAVERSION
        if (BGSMessageHandler::QWarningCount() != uiwarn)
            BSWARNING(WARN_MASTERFILE, "Warnings were encountered while initializing conditions for quest '%s' (%08X).", GetFormEditorID(),
                      GetFormID());
        uiwarn = BGSMessageHandler::QWarningCount();
#endif
        QStoryManagerConditions()->InitItem(this);
#ifdef BETAVERSION
        if (BGSMessageHandler::QWarningCount() > uiwarn)
            BSWARNING(WARN_MASTERFILE, "Warnings were encountered while initializing story manager conditions for quest '%s' (%08X).",
                      GetFormEditorID(), GetFormID());
#endif

        for (TESQuestStage *pstage : m_listStages)
            pstage->InitItem(this);
        for (BGSQuestObjective *pobjective : m_listObjectives)
            pobjective->InitItem(this);

        unsigned int uitempint;
        if (!InitItemT(pNonDormantLocation, uitempint, this)) {
            BSWARNING(WARN_MASTERFILE, "Could not find non dormant location (%08X) on quest '%s' (%08X)", uitempint, GetFormEditorID(),
                      GetFormID());
        } else if (pNonDormantLocation) {
            SetWantDormant(true);
        }
        if (!InitItemT(pQuestCompleteXPGlobal, uitempint, this))
            BSWARNING(WARN_MASTERFILE, "Could not find quest completion XP (%08X) on quest '%s' (%08X)", uitempint, GetFormEditorID(),
                      GetFormID());

        if (!m_listObjectives.QEmpty() && data.ucQuestType != 6 && data.ucQuestType != 0) {
            bool questCompletes = false;
            for (TESQuestStage *pstage : m_listStages) {
                pstage->ForEachStageItem([&questCompletes](TESQuestStageItem *apItem) -> BSContainer::ForEachResult {
                    questCompletes = apItem->GetEndQuest();
                    return questCompletes ? BSContainer::Stop : BSContainer::Continue;
                });
                if (questCompletes)
                    break;
            }
            if (questCompletes) {
                if (!pQuestCompleteXPGlobal)
                    BSWARNING(WARN_MASTERFILE, "Quest '%s' (%08X) has no completion XP.", GetFormEditorID(), GetFormID());
                else if (pQuestCompleteXPGlobal->GetValue() == 0.0f)
                    BSWARNING(WARN_MASTERFILE, "Quest '%s' (%08X) has a completion XP of zero.", GetFormEditorID(), GetFormID());
            }
        }

        SetStartsEnabled(QEnabled());
        CheckForRepeatConditions();
        SetInitialized(true);
    }
}
#endif

#ifdef BETAVERSION
void AliasFollowingDependencyWarn(BGSBaseAlias *apAlias, BGSBaseAlias *apDependentAlias) {
    const char *pString = apAlias->QName().QString();
    const char *pValue = pString ? pString : "UNNAMED";
    if (apDependentAlias) {
        const char *pString2 = apDependentAlias->QName().QString();
        BSWARNING(WARN_QUESTS, "Alias '%s' %u uses non-preceding alias '%s' %u. This alias cannot be filled.", pValue, apAlias->QID(),
            pString2 ? pString2 : "UNNAMED", apDependentAlias->QID());
    } else {
        BSWARNING(WARN_QUESTS, "Alias '%s' %u uses non-preceding UNKNOWN alias. This alias cannot be filled.", pValue, apAlias->QID());
    }
}
#endif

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

bool TESQuest::IsStageDone(unsigned short ausIndex) {
    unsigned int uichain = StageTable.GetFirst(ausIndex);
    if (BSTSmallIndexScatterTableUtil::QValidIndex(uichain)) {
        TESQuestStage **objects = &m_listStages.GetFirst();
        bool bfound = objects[uichain >> 16]->GetIndex() == ausIndex;
        while (!bfound && BSTSmallIndexScatterTableUtil::QValidNext(uichain)) {
            uichain = StageTable.GetNext(uichain);
            bfound = objects[uichain >> 16]->GetIndex() == ausIndex;
        }
        if (bfound && objects[uichain >> 16]->GetDone())
            return true;
    }
    return false;
}

void TESQuest::FindCurrentStage() {
    unsigned short usstage = 0;
    for (TESQuestStage *pstage : m_listStages) {
        if (pstage->GetDone() && pstage->GetIndex() > usstage)
            usstage = pstage->GetIndex();
    }
    if (usstage > usCurrentStage)
        usCurrentStage = usstage;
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

int QuestSorter::operator()(const TESQuest *apQuest1, const TESQuest *apQuest2) const {
    int iret = 0;
    if (apQuest1->GetFormID() > apQuest2->GetFormID())
        iret = 1;
    else if (apQuest2->GetFormID() > apQuest1->GetFormID())
        iret = -1;
    return iret;
}

}  // namespace

void TESQuest::FreeAllChildData(bool abForce) {
    if (abForce || (QHasDialogueData() && (!GetStartsEnabled() || QWantDormant()))) {
        ForEachTopicInfo([](TESTopicInfo *apInfo) -> BSContainer::ForEachResult {
            pSaveLoadGame->UnloadForm(apInfo, false);
            return BSContainer::Continue;
        });
        ForEachScene([](BGSScene *apScene) -> BSContainer::ForEachResult {
            pSaveLoadGame->UnloadForm(apScene, false);
            return BSContainer::Continue;
        });
        SetHasDialogueData(false);

        if (!abForce) {
            for (BGSScene *pscene : ScenesA) {
                if (pscene)
                    pscene->SetSceneActive(false);
            }
        }

        ForEachTopicArray(ClearArraysFunctor());
        for (unsigned int i = 0; i < BRANCHED_DIALOGUE_TYPE_COUNT; ++i)
            BranchedDialogueA[i].Clear();

        ScenesA.ConditionalRemove([this](BGSScene *apScene, bool &abRemove) -> BSContainer::ForEachResult {
            if (apScene && apScene->QTemplateScene()) {
                TESDataHandler::QInstance().ReleaseForm(apScene);
                apScene->SetParentQuest(nullptr);
                if (pPlayer && pPlayer->QOnlyGetAllowDialogueCameraScene() == apScene)
                    pPlayer->SetSceneAllowsDialogueCamera(nullptr);
                delete apScene;
                abRemove = true;
            }
            return BSContainer::Continue;
        }, true);
        for (BGSScene *pscene : ScenesA) {
            if (pscene) {
                if (pPlayer && pPlayer->QOnlyGetAllowDialogueCameraScene() == pscene)
                    pPlayer->SetSceneAllowsDialogueCamera(nullptr);
                TESDataHandler::QInstance().ReleaseForm(pscene);
                pscene->SetParentQuest(nullptr);
                delete pscene;
            }
        }
        ScenesA.Clear(true);
    }
}

namespace {

ActorDialogueChecker::ActorDialogueChecker(TESQuest *apQuest) : pTestQuest(apQuest), bSafe(true) {}

BSContainer::ForEachResult ActorDialogueChecker::operator()(BSPointerHandle<Actor> ahActor) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(ahActor);
    if (spactor) {
        DialogueItem *presp = spactor->GetCurrentAIProcess() ? spactor->GetCurrentAIProcess()->GetGreetingInfo() : nullptr;
        bSafe = !(presp && presp->GetInfo() && presp->GetQuest() == pTestQuest);
    }
    return bSafe ? BSContainer::Continue : BSContainer::Stop;
}

bool ActorDialogueChecker::QSafe() const {
    return bSafe;
}

}  // namespace

void TESQuest::SwapAliasedRefs(BGSRefAlias &arAlias, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOldRef,
                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahNewRef) {
    unsigned int uiAliasIndex = GetAliasIndex(arAlias);
    if (uiAliasIndex != 0xFFFFFFFF)
        SwapAliasedRefsAt(uiAliasIndex, ahOldRef, ahNewRef);
}

BGSStoryManagerTreeVisitor::VisitControl TESQuest::AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) {
    return aVisitor.VisitQuest(*this);
}

BSContainer::ForEachResult TESQuest::ContainsDialogueOfSubtypeFunctor::operator()(TESTopic *apTopic) {
    if (!pBranch || apTopic->QOwnerBranch() == pBranch) {
        if (apTopic->QDialogueSubtype() == eSubtype)
            pResult = apTopic;
    }
    return pResult ? BSContainer::Stop : BSContainer::Continue;
}

namespace {

ContainsKeywordDialogueFunctor::ContainsKeywordDialogueFunctor(BGSKeyword *apKeyword, BGSDialogueBranch *apBranch)
    : pResult(nullptr), pKeyword(apKeyword), pBranch(apBranch) {}

BSContainer::ForEachResult ContainsKeywordDialogueFunctor::operator()(TESTopic *apTopic) {
    if (!pBranch || apTopic->QOwnerBranch() == pBranch) {
        switch (apTopic->QDialogueSubtype()) {
        case DST_PLAYERDIALOGUE_PLAYER_RUMOR:
            if (!pKeyword)
                pResult = apTopic;
            break;
        case DST_PLAYERDIALOGUE_CUSTOM:
            if (pKeyword == apTopic->QSubtypeKeyword())
                pResult = apTopic;
            break;
        }
    }
    return pResult ? BSContainer::Stop : BSContainer::Continue;
}

}  // namespace

TESTopic *TESQuest::GetContainsKeywordDialogue(BGSKeyword *apKeyword, BGSDialogueBranch *apBranch) {
    ContainsKeywordDialogueFunctor ckdf(apKeyword, apBranch);
    ForEachTopicArray(ForEachTopicFunctor<ContainsKeywordDialogueFunctor>(ckdf));
    return ckdf.pResult;
}

BSContainer::ForEachResult TESQuest::HasHellosFunctor::operator()(TESTopic *apTopic) {
    if (apTopic->QDialogueSubtype() == DST_MISC_HELLO)
        bHello = true;
    return BSContainer::Continue;
}

BSContainer::ForEachResult TESQuest::HasGreetingsFunctor::operator()(TESTopic *apTopic) {
    if (apTopic->QDialogueSubtype() == DST_MISC_GREETING)
        bGreeting = true;
    return BSContainer::Continue;
}

BSContainer::ForEachResult TESQuest::ClearAllSaidOnceInfosFunctor::operator()(TESTopic *apTopic) {
    apTopic->ClearSaidOnceInfos();
    return BSContainer::Continue;
}

void TESQuest::RunActiveScenes() {
    BGSScene **pData = ScenesA.QEmpty() ? 0 : &ScenesA.GetFirst();
    void *pOtherData = ScenesA.QEmpty() ? 0 : &(&ScenesA.GetFirst())[ScenesA.QSize()];
    for (; pData != pOtherData; ++pData) {
        BGSScene *scene = *pData;
        if (scene && scene->QSceneActive() && (!UI::QInstance().QMenuMode() || (scene->QBroadCastScene()
            && !TESAudio::QRadioCategoryPaused())))
            scene->RunScene();
    }
}

void TESQuest::StartOrEndScenes() {
    ForEachScene([](BGSScene *apScene) -> BSContainer::ForEachResult {
        if (apScene && apScene->QSceneActive()) {
            if (!UI::QInstance().QMenuMode() || apScene->QBroadCastScene())
                apScene->StartOrEndScene();
        }
        return BSContainer::Continue;
    });
}

BSContainer::ForEachResult TESQuest::OnStartUpShutDownFunctor::operator()(BGSScene *apScene) {
    if (apScene && (!bActive || apScene->QStartsEnabled()))
        apScene->SetSceneActive(bActive);
    return BSContainer::Continue;
}

BSContainer::ForEachResult TESQuest::RunActiveSceneFunctor::operator()(BGSScene *apScene) {
    if (apScene && apScene->QSceneActive()) {
        bool bResult = !UI::QInstance().QMenuMode() || (apScene->QBroadCastScene() && !TESAudio::QRadioCategoryPaused());
        if (bResult)
            apScene->RunScene();
    }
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

BSContainer::ForEachResult TESQuest::ClearArraysFunctor::operator()(BGSDialogueBranch *apBranch, BSTArray<TESTopic *> *apArray) const {
    if (apArray) {
        apArray->ForEach([](TESTopic *apTopic) -> BSContainer::ForEachResult {
            if (apTopic) {
                TESDataHandler::QInstance().ReleaseForm(apTopic);
                apTopic->SetOwnerQuest(nullptr);
                delete apTopic;
            }
            return BSContainer::Continue;
        });
        apArray->Clear(true);
    }
    if (apBranch && apBranch->QType() < BRANCHED_DIALOGUE_TYPE_COUNT) {
        TESDataHandler::QInstance().ReleaseForm(apBranch);
        apBranch->ClearQuest();
        delete apBranch;
        delete apArray;
    }
    return BSContainer::Continue;
}

void TESQuest::CollectInstanceData() {
    BGSQuestInstanceText *pCreateInstanceData = BGSQuestInstanceText::CreateInstanceData(this, uiCurrentInstanceID + 1);
    if (pCreateInstanceData) {
        ++uiCurrentInstanceID;
        InstanceDataA.Add(pCreateInstanceData);
        AddChange(0x8000000);
    }
}

const BGSQuestInstanceText *TESQuest::GetInstanceData(unsigned int auiInstanceID) const {
    const BGSQuestInstanceText *pretdata = 0;
    for (unsigned int i = 0; i < InstanceDataA.QSize(); ++i) {
        if (pretdata)
            break;
        BGSQuestInstanceText *entry = (&InstanceDataA.GetFirst())[i];
        if (entry && entry->QID() == auiInstanceID)
            pretdata = entry;
    }
    return pretdata;
}

void TESQuest::SetCurrentJournalText(unsigned short ausStage, unsigned char aucStageItem) {
    unsigned int id = uiCurrentInstanceID;
    BGSQuestInstanceText *pdata = 0;
    for (unsigned int i = 0; i < InstanceDataA.QSize() && !pdata; ++i) {
        BGSQuestInstanceText *record = (&InstanceDataA.GetFirst())[i];
        if (record && record->QID() == id)
            pdata = record;
    }
    if (pdata)
        pdata->SetJournalText(ausStage, aucStageItem);
}

void TESQuest::GetCurrentJournalText(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutString) const {
    unsigned int key = uiCurrentInstanceID;
    BGSQuestInstanceText *pdata = 0;
    for (unsigned int i = 0; i < InstanceDataA.QSize(); ++i) {
        if (pdata)
            break;
        BGSQuestInstanceText *pQuestInstanceText = (&InstanceDataA.GetFirst())[i];
        if (pQuestInstanceText && pQuestInstanceText->QID() == key)
            pdata = pQuestInstanceText;
    }
    if (pdata)
        pdata->GetJournalText(this, arOutString);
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
