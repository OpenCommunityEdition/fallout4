#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "Script\\EventHandlers\\BGSGameScriptQuestCallbackMgr.cpp"

namespace GameScript { namespace {

const BSFixedString OnAliasShutdownEventC("OnAliasShutdown");
const BSFixedString OnQuestShutdownEventC("OnQuestShutdown");

ScriptWithStage::ScriptWithStage() : bSetStageOnStart(false), uiStageToSet(0), uiStackID(0) {}

ScriptWithStage::ScriptWithStage(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine *apVM)
    : bSetStageOnStart(abSetStageOnStart), uiStageToSet(auiStageToSet), uiStackID(auiStackID), pVM(apVM) {}

ScriptWithStage::ScriptWithStage(const ScriptWithStage &akOther)
    : bSetStageOnStart(akOther.bSetStageOnStart), uiStageToSet(akOther.uiStageToSet), uiStackID(akOther.uiStackID), pVM(akOther.pVM) {}

bool ScriptWithStage::Save(BSStorage &arkStorage) const {
    BSTSmartPointer<BSScript::IVirtualMachine> pGlobalVM;
    QGlobalScriptVM(pGlobalVM);
    bool bRetVal = pGlobalVM == pVM && arkStorage.Write(static_cast<unsigned char>(bSetStageOnStart ? 1 : 0)) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arkStorage.Write(uiStageToSet) == BSStorageDefs::NONE;
    bRetVal = bRetVal && arkStorage.Write(uiStackID) == BSStorageDefs::NONE;
    return bRetVal;
}

bool ScriptWithStage::Load(const BSStorage &akStorage) {
    QGlobalScriptVM(pVM);
    unsigned char ucSetStageFlag = 0;
    bool bRetVal = akStorage.Read(ucSetStageFlag) == BSStorageDefs::NONE;
    bSetStageOnStart = ucSetStageFlag != 0;
    bRetVal = bRetVal && akStorage.Read(uiStageToSet) == BSStorageDefs::NONE;
    bRetVal = bRetVal && akStorage.Read(uiStackID) == BSStorageDefs::NONE;
    return bRetVal;
}

SaveItemsDoneFunctor::SaveItemsDoneFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveItemsDoneFunctor::QSuccess() const {
    return bSuccess;
}

BSContainer::ForEachResult SaveItemsDoneFunctor::operator()(unsigned int auiItem, bool abDone) {
    bSuccess = bSuccess && rkStorage.Write(auiItem) == BSStorageDefs::NONE;
    bSuccess = bSuccess && rkStorage.Write(static_cast<unsigned char>(abDone ? 1 : 0)) == BSStorageDefs::NONE;
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}

WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts() : uiItemsLeft(0) {}

bool WaitingOnQuestStageItemScripts::QEmpty() const {
    return kScripts.QEmpty();
}

void WaitingOnQuestStageItemScripts::AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    kScripts.Add(SuspendedScript(auiStackID, apVM));
}

WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts(TESQuest *apQuest, unsigned int auiStage) : uiItemsLeft(0) {
    TESQuestStage *pStage = apQuest->GetStage(static_cast<unsigned short>(auiStage));
    if (pStage) {
        pStage->ForEachStageItem([this](const TESQuestStageItem *apItem) -> BSContainer::ForEachResult {
            ++uiItemsLeft;
            kItemsDone.SetAt(apItem->GetIndex(), false);
            return BSContainer::Continue;
        });
    }
}

void WaitingOnQuestStageItemScripts::ClearWait(unsigned int auiStackID) {
    bool bDone = false;
    for (unsigned int uiCurItem = 0; uiCurItem < kScripts.QSize() && !bDone; ++uiCurItem) {
        bDone = kScripts[uiCurItem].uiStackID == auiStackID;
        if (bDone)
            kScripts.Remove(uiCurItem);
    }
}

void WaitingOnQuestStageItemScripts::HandleItemDone(unsigned int auiItemID) {
    bool bItemDone;
    if (kItemsDone.GetAt(auiItemID, bItemDone) && !bItemDone) {
        kItemsDone.SetAt(auiItemID, true);
        if (uiItemsLeft > 0)
            --uiItemsLeft;
    }

    if (uiItemsLeft == 0) {
        for (unsigned int uiCurScript = 0; uiCurScript < kScripts.QSize(); ++uiCurScript) {
            SuspendedScript *pScript = &kScripts[uiCurScript];
            pScript->pVM->ReturnFromLatent(pScript->uiStackID, BSScript::TypeTraits<bool>::CreateVarFromValue(true, *pScript->pVM));
        }
        kScripts.Clear(true);
    }
}

bool WaitingOnQuestStageItemScripts::Save(BSStorage &arkStorage) const {
    bool bRetVal = SaveSuspendedScriptArray(arkStorage, kScripts);
    bRetVal = bRetVal && arkStorage.Write(kItemsDone.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SaveItemsDoneFunctor kFunctor(arkStorage);
        kItemsDone.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess() && arkStorage.Write(uiItemsLeft) == BSStorageDefs::NONE;
    }
    return bRetVal;
}

bool WaitingOnQuestStageItemScripts::Load(const BSStorage &akStorage) {
    bool bRetVal = LoadSuspendedScriptArray(akStorage, kScripts);
    unsigned int uiCount = 0;
    bRetVal = bRetVal && akStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
        unsigned int uiItemID;
        unsigned char ucDone;
        bRetVal = akStorage.Read(uiItemID) == BSStorageDefs::NONE && akStorage.Read(ucDone) == BSStorageDefs::NONE;
        if (bRetVal)
            kItemsDone.SetAt(uiItemID, ucDone != 0);
    }
    bRetVal = bRetVal && akStorage.Read(uiItemsLeft) == BSStorageDefs::NONE;
    return bRetVal;
}

WriteScriptsWithStageFunctor::WriteScriptsWithStageFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool WriteScriptsWithStageFunctor::QSuccess() const {
    return bSuccess;
}

BSContainer::ForEachResult WriteScriptsWithStageFunctor::operator()(const ScriptWithStage &akScript) {
    bSuccess = bSuccess && akScript.Save(rkStorage);
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}

UnregisterAliasForEventsFunctor::UnregisterAliasForEventsFunctor(BSScript::IObjectHandlePolicy &arkHandlePolicy)
    : rkHandlePolicy(arkHandlePolicy) {}

BSContainer::ForEachResult UnregisterAliasForEventsFunctor::operator()(const BGSBaseAlias *apAlias) const {
    if (apAlias) {
        unsigned __int64 hObj = rkHandlePolicy.GetHandleForObject(ALIAS_ID, apAlias);
        GameVM::QInstance().UnregisterForAllEvents(hObj);
    }
    return BSContainer::Continue;
}

}}  // namespace GameScript

namespace GameScript { namespace QuestMgrInternal {

WaitingOnQuestStartScripts::WaitingOnQuestStartScripts() {}

void WaitingOnQuestStartScripts::AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID,
                                                  BSScript::IVirtualMachine *apVM) {
    kScripts.Add(ScriptWithStage(abSetStageOnStart, auiStageToSet, auiStackID, apVM));
}

void WaitingOnQuestStartScripts::ResumeAllScripts(TESQuest *apQuestResumed, bool abStarted, bool abFailed) {
    for (unsigned int uiCurScript = 0; uiCurScript < kScripts.QSize(); ++uiCurScript) {
        ScriptWithStage *pScript = &kScripts[uiCurScript];
        bool bScriptReturnValue = !abFailed;
        unsigned int uiStageToSet = pScript->uiStageToSet;
        if (apQuestResumed) {
            if (abStarted && !abFailed) {
                if (pScript->bSetStageOnStart) {
                    // the script goes on when the items of the stage are done
                    bScriptReturnValue = QuestCallbackMgr::QInstance().WaitForQuestStage(apQuestResumed->GetFormID(), uiStageToSet,
                                                                                         pScript->uiStackID, pScript->pVM.GetPtr());
                    if (bScriptReturnValue) {
                        bScriptReturnValue = apQuestResumed->SetStage(static_cast<unsigned short>(uiStageToSet));
                        if (bScriptReturnValue)
                            continue;
                        QuestCallbackMgr::QInstance().ClearStageWait(apQuestResumed->GetFormID(), uiStageToSet, pScript->uiStackID);
                    }
                } else {
                    bScriptReturnValue = true;
                }
            }
        }
        pScript->pVM->ReturnFromLatent(pScript->uiStackID, BSScript::TypeTraits<bool>::CreateVarFromValue(bScriptReturnValue, *pScript->pVM));
    }
    kScripts.Clear(true);
}

bool WaitingOnQuestStartScripts::Save(BSStorage &arkStorage) const {
    bool bRetVal = arkStorage.Write(kScripts.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        WriteScriptsWithStageFunctor kFunctor(arkStorage);
        kScripts.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool WaitingOnQuestStartScripts::Load(const BSStorage &akStorage) {
    unsigned int uiCount = 0;
    bool bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
        ScriptWithStage kItem;
        bRetVal = kItem.Load(akStorage);
        if (bRetVal)
            kScripts.Add(kItem);
    }
    return bRetVal;
}

WaitingOnQuestStageScripts::WaitingOnQuestStageScripts(unsigned int auiQuestFormID) : uiQuestFormID(auiQuestFormID) {}

bool WaitingOnQuestStageScripts::QEmpty() const {
    return kStages.QSize() == 0;
}

bool WaitingOnQuestStageScripts::AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    BSTSmartPointer<WaitingOnQuestStageItemScripts> pWaitingScripts;
    if (!kStages.GetAt(auiStageToWaitFor, pWaitingScripts) || !pWaitingScripts) {
        TESForm *pQuestForm = TESForm::GetFormByNumericID(uiQuestFormID);
        if (pQuestForm->GetFormType() == QUST_ID) {
            pWaitingScripts = BSTSmartPointer<WaitingOnQuestStageItemScripts>(
                new WaitingOnQuestStageItemScripts(static_cast<TESQuest *>(pQuestForm), auiStageToWaitFor));
            kStages.SetAt(auiStageToWaitFor, pWaitingScripts);
        }
    }
    if (pWaitingScripts)
        pWaitingScripts->AddWaitingScript(auiStackID, apVM);
    return pWaitingScripts != 0;
}

void WaitingOnQuestStageScripts::ClearWait(unsigned int auiStageToWaitFor, unsigned int auiStackID) {
    BSTSmartPointer<WaitingOnQuestStageItemScripts> pWaitingScripts;
    if (kStages.GetAt(auiStageToWaitFor, pWaitingScripts) && pWaitingScripts) {
        pWaitingScripts->ClearWait(auiStackID);
        if (pWaitingScripts->QEmpty())
            kStages.Remove(auiStageToWaitFor);
    }
}

void WaitingOnQuestStageScripts::HandleItemDone(unsigned int auiStageID, unsigned int auiItemID) {
    BSTSmartPointer<WaitingOnQuestStageItemScripts> pWaitingScripts;
    if (kStages.GetAt(auiStageID, pWaitingScripts) && pWaitingScripts) {
        pWaitingScripts->HandleItemDone(auiItemID);
        if (pWaitingScripts->QEmpty())
            kStages.Remove(auiStageID);
    }
}

bool WaitingOnQuestStageScripts::Save(BSStorage &arkStorage) const {
    bool bRetVal = arkStorage.Write(kStages.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        WriteIntMapFunctor<BSTSmartPointer<WaitingOnQuestStageItemScripts>> kFunctor(arkStorage, false);
        kStages.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool WaitingOnQuestStageScripts::Load(const BSStorage &akStorage) {
    unsigned int uiCount = 0;
    bool bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
    BSTSmartPointer<WaitingOnQuestStageItemScripts> pItem;
    unsigned int uiStageID = 0;
    for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
        bRetVal = akStorage.Read(uiStageID) == BSStorageDefs::NONE;
        if (bRetVal) {
            pItem = new WaitingOnQuestStageItemScripts;
            bRetVal = pItem->Load(akStorage);
            if (bRetVal)
                kStages.SetAt(uiStageID, pItem);
        }
    }
    return bRetVal;
}

WaitingOnProcessEventScripts::WaitingOnProcessEventScripts() {}

void WaitingOnProcessEventScripts::AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    kScripts.Add(ScriptWithStage(false, 0, auiStackID, apVM));
}

void WaitingOnProcessEventScripts::ResumeAllScripts(bool abQuestStarted) {
    for (unsigned int uiCurScript = 0; uiCurScript < kScripts.QSize(); ++uiCurScript) {
        ScriptWithStage *pScript = &kScripts[uiCurScript];
        pScript->pVM->ReturnFromLatent(pScript->uiStackID, BSScript::TypeTraits<bool>::CreateVarFromValue(abQuestStarted, *pScript->pVM));
    }
    kScripts.Clear(true);
}

bool WaitingOnProcessEventScripts::Save(BSStorage &arkStorage) const {
    bool bRetVal = arkStorage.Write(kScripts.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        WriteScriptsWithStageFunctor kFunctor(arkStorage);
        kScripts.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool WaitingOnProcessEventScripts::Load(const BSStorage &akStorage) {
    unsigned int uiCount = 0;
    bool bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
    for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
        ScriptWithStage kItem;
        bRetVal = kItem.Load(akStorage);
        if (bRetVal)
            kScripts.Add(kItem);
    }
    return bRetVal;
}

}}  // namespace GameScript::QuestMgrInternal

namespace GameScript {

QuestCallbackMgr::QuestCallbackMgr() {
    TESObjectREFR_Events::RegisterForQuestStageItemDone(this);
    TESObjectREFR_Events::RegisterForQuestStartStop(this);
    TESObjectREFR_Events::RegisterForEventProcessed(this);
}

QuestCallbackMgr::~QuestCallbackMgr() {
    TESObjectREFR_Events::UnregisterForQuestStageItemDone(this);
    TESObjectREFR_Events::UnregisterForQuestStartStop(this);
    TESObjectREFR_Events::UnregisterForEventProcessed(this);
}

bool QuestCallbackMgr::WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID,
                                         BSScript::IVirtualMachine *apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 645);
    bool bRetVal = false;
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pWaitingScripts;
    if (!kWaitingOnQuestStage.GetAt(auiQuestFormID, pWaitingScripts) || !pWaitingScripts) {
        pWaitingScripts =
            BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts>(new QuestMgrInternal::WaitingOnQuestStageScripts(auiQuestFormID));
        kWaitingOnQuestStage.SetAt(auiQuestFormID, pWaitingScripts);
    }
    if (pWaitingScripts)
        bRetVal = pWaitingScripts->AddWaitingScript(auiStageToWaitFor, auiStackID, apVM);
    return bRetVal;
}

void QuestCallbackMgr::ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID) {
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pWaitingScripts;
    if (kWaitingOnQuestStage.GetAt(auiQuestFormID, pWaitingScripts) && pWaitingScripts) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 669);
        pWaitingScripts->ClearWait(auiStageToWaitFor, auiStackID);
        if (pWaitingScripts->QEmpty())
            kWaitingOnQuestStage.Remove(auiQuestFormID);
    }
}

BSEventNotifyControl QuestCallbackMgr::ProcessEvent(const TESQuestStageItemDoneEvent &arEvent, BSTEventSource<TESQuestStageItemDoneEvent> *) {
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pWaitingScripts;
    if (kWaitingOnQuestStage.GetAt(arEvent.uiQuestFormID, pWaitingScripts) && pWaitingScripts) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 686);
        pWaitingScripts->HandleItemDone(arEvent.usStageID, arEvent.ucItemID);
        if (pWaitingScripts->QEmpty())
            kWaitingOnQuestStage.Remove(arEvent.uiQuestFormID);
    }
    return Continue;
}

BSEventNotifyControl QuestCallbackMgr::ProcessEvent(const TESQuestStartStopEvent &arEvent, BSTEventSource<TESQuestStartStopEvent> *) {
    TESForm *pQuestForm = TESForm::GetFormByNumericID(arEvent.uiQuestFormID);
    if (pQuestForm && pQuestForm->GetFormType() == QUST_ID) {
        TESQuest *pQuest = static_cast<TESQuest *>(pQuestForm);
        if (!arEvent.bQuestStarted) {
            // the quest and its aliases get a last event before they are unregistered
            GameVM &rGameVM = GameVM::QInstance();
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
            rGameVM.QVM(spVM);
            BSScript::IObjectHandlePolicy &rHandlePolicy = spVM->GetObjectHandlePolicy();
            const unsigned __int64 QuestHandle = rHandlePolicy.GetHandleForObject(pQuest->GetFormType(), pQuest);

            rGameVM.SendEventToObjectAndRelated(QuestHandle, OnQuestShutdownEventC, BSScript::ZeroFunctionArguments, nullptr);
            pQuest->ForEachAlias([&rHandlePolicy, &rGameVM](const BGSBaseAlias *apAlias) -> BSContainer::ForEachResult {
                const unsigned __int64 AliasHandle = rHandlePolicy.GetHandleForObject(ALIAS_ID, apAlias);
                rGameVM.SendEventToObjectAndRelated(AliasHandle, OnAliasShutdownEventC, BSScript::ZeroFunctionArguments, nullptr);
                return BSContainer::Continue;
            });

            rGameVM.UnregisterForAllEvents(QuestHandle);
            UnregisterAliasForEventsFunctor unregisterFunctor(rHandlePolicy);
            pQuest->ForEachAlias(unregisterFunctor);
        }

        BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStartLock);
        BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts> spWaitingScripts;
        if (kWaitingOnQuestStart.GetAt(arEvent.uiQuestFormID, spWaitingScripts) && spWaitingScripts) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 732);
            spWaitingScripts->ResumeAllScripts(pQuest, arEvent.bQuestStarted, arEvent.bQuestFailed);
            kWaitingOnQuestStart.Remove(arEvent.uiQuestFormID);
        }
    }
    return Continue;
}

BSEventNotifyControl QuestCallbackMgr::ProcessEvent(const BGSEventProcessedEvent &arEvent, BSTEventSource<BGSEventProcessedEvent> *) {
    BSAutoLock<BSSpinLock> kLock(kWaitingOnProcessEventLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts> pWaitingScripts;
    if (kWaitingOnProcessEvent.GetAt(arEvent.uiEventID, pWaitingScripts) && pWaitingScripts) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 750);
        pWaitingScripts->ResumeAllScripts(arEvent.bStartedQuest);
        kWaitingOnProcessEvent.Remove(arEvent.uiEventID);
    }
    return Continue;
}

bool QuestCallbackMgr::SaveGame(BSStorage &arkStorage) const {
    bool bRetVal = true;
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStartLock);
        bRetVal = arkStorage.Write(kWaitingOnQuestStart.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts>> kFunctor(arkStorage, true);
            kWaitingOnQuestStart.ForEach(kFunctor);
            bRetVal = kFunctor.QSuccess();
        }
    }
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
        bRetVal = bRetVal && arkStorage.Write(kWaitingOnQuestStage.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts>> kFunctor(arkStorage, true);
            kWaitingOnQuestStage.ForEach(kFunctor);
            bRetVal = kFunctor.QSuccess();
        }
    }
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnProcessEventLock);
        bRetVal = bRetVal && arkStorage.Write(kWaitingOnProcessEvent.QSize()) == BSStorageDefs::NONE;
        if (bRetVal) {
            WriteIntMapFunctor<BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts>> kFunctor(arkStorage, true);
            kWaitingOnProcessEvent.ForEach(kFunctor);
            bRetVal = kFunctor.QSuccess();
        }
    }
    return bRetVal;
}

bool QuestCallbackMgr::LoadGame(const BSStorage &akStorage) {
    unsigned int uiCount = 0;
    unsigned int uiQuestFormID = 0;
    bool bRetVal;
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStartLock);
        bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
        BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts> pItem;
        for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
            bRetVal = ReadFormIDFromSave(akStorage, uiQuestFormID);
            if (bRetVal) {
                pItem = new QuestMgrInternal::WaitingOnQuestStartScripts;
                bRetVal = pItem->Load(akStorage);
                if (bRetVal)
                    kWaitingOnQuestStart.SetAt(uiQuestFormID, pItem);
            }
        }
    }
    if (bRetVal) {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
        bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
        BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts> pItem;
        for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
            bRetVal = ReadFormIDFromSave(akStorage, uiQuestFormID);
            if (bRetVal) {
                pItem = new QuestMgrInternal::WaitingOnQuestStageScripts(uiQuestFormID);
                bRetVal = pItem->Load(akStorage);
                if (bRetVal)
                    kWaitingOnQuestStage.SetAt(uiQuestFormID, pItem);
            }
        }
    }
    if (bRetVal) {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnProcessEventLock);
        unsigned int uiEventID = 0;
        bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
        BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts> pItem;
        for (unsigned int uiCurItem = 0; uiCurItem < uiCount && bRetVal; ++uiCurItem) {
            bRetVal = ReadFormIDFromSave(akStorage, uiEventID);
            if (bRetVal) {
                pItem = new QuestMgrInternal::WaitingOnProcessEventScripts;
                bRetVal = pItem->Load(akStorage);
                if (bRetVal)
                    kWaitingOnProcessEvent.SetAt(uiEventID, pItem);
            }
        }
    }
    return bRetVal;
}

void QuestCallbackMgr::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 872);
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStartLock);
        kWaitingOnQuestStart.Clear(false);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStageLock);
        kWaitingOnQuestStage.Clear(false);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kWaitingOnProcessEventLock);
        kWaitingOnProcessEvent.Clear(false);
    }
}

void QuestCallbackMgr::WaitForQuestStartImpl(unsigned int auiQuestFormID, bool abSetStageOnStart, unsigned int auiStageToSet,
                                             unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 896);
    BSAutoLock<BSSpinLock> kLock(kWaitingOnQuestStartLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts> pWaitingScripts;
    if (!kWaitingOnQuestStart.GetAt(auiQuestFormID, pWaitingScripts) || !pWaitingScripts) {
        pWaitingScripts = BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts>(new QuestMgrInternal::WaitingOnQuestStartScripts);
        kWaitingOnQuestStart.SetAt(auiQuestFormID, pWaitingScripts);
    }
    if (pWaitingScripts)
        pWaitingScripts->AddWaitingScript(abSetStageOnStart, auiStageToSet, auiStackID, apVM);
}

void QuestCallbackMgr::WaitForProcessEventImpl(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 914);
    BSAutoLock<BSSpinLock> kLock(kWaitingOnProcessEventLock);
    BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts> pWaitingScripts;
    if (!kWaitingOnProcessEvent.GetAt(auiEventID, pWaitingScripts) || !pWaitingScripts) {
        pWaitingScripts = BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts>(new QuestMgrInternal::WaitingOnProcessEventScripts);
        kWaitingOnProcessEvent.SetAt(auiEventID, pWaitingScripts);
    }
    if (pWaitingScripts)
        pWaitingScripts->AddWaitingScript(auiStackID, apVM);
}

}  // namespace GameScript
