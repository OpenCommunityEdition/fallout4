#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bstsmartpointer.h"

class BGSBaseAlias;
class BSStorage;
class TESQuest;

namespace BSScript {
class IVirtualMachine;
struct IObjectHandlePolicy;
}

namespace GameScript {
struct SuspendedScript;
}

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnProcessEventScripts;
class WaitingOnQuestStartScripts;
}}

namespace GameScript {

namespace {

struct ScriptWithStage {
    ScriptWithStage(const ScriptWithStage &);
    ScriptWithStage(bool, unsigned int, unsigned int, BSScript::IVirtualMachine *);
    ScriptWithStage();
    ScriptWithStage &operator=(const ScriptWithStage &);
    bool Save(BSStorage &) const;
    bool Load(const BSStorage &);
    bool bSetStageOnStart;
    unsigned int uiStageToSet;
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

class SaveItemsDoneFunctor {
    SaveItemsDoneFunctor(const SaveItemsDoneFunctor &);
public:
    SaveItemsDoneFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int, bool);
private:
    SaveItemsDoneFunctor &operator=(const SaveItemsDoneFunctor &);
    bool bSuccess;
    BSStorage &rkStorage;
};

class WaitingOnQuestStageItemScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageItemScripts(TESQuest *, unsigned int);
    WaitingOnQuestStageItemScripts();
    bool QEmpty() const;
    void AddWaitingScript(unsigned int, BSScript::IVirtualMachine *);
    void ClearWait(unsigned int);
    void HandleItemDone(unsigned int);
    bool Save(BSStorage &) const;
    bool Load(const BSStorage &);
private:
    BSTArray<SuspendedScript> kScripts;
    BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> kItemsDone;
    unsigned int uiItemsLeft;
};

class WriteScriptsWithStageFunctor {
    WriteScriptsWithStageFunctor(const WriteScriptsWithStageFunctor &);
public:
    WriteScriptsWithStageFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const ScriptWithStage &);
private:
    WriteScriptsWithStageFunctor &operator=(const WriteScriptsWithStageFunctor &);
    bool bSuccess;
    BSStorage &rkStorage;
};

template <class T>
class WriteIntMapFunctor {
    WriteIntMapFunctor(const WriteIntMapFunctor<T> &);
public:
    WriteIntMapFunctor(BSStorage &arkStorage, bool abKeyIsFormID)
        : bSuccess(true), bKeyIsFormID(abKeyIsFormID), rkStorage(arkStorage) {}

    bool QSuccess() const { return bSuccess; }

    BSContainer::ForEachResult operator()(unsigned int auiKey, const T &akValue) {
        if (bKeyIsFormID)
            bSuccess = bSuccess && WriteFormIDToSave(rkStorage, auiKey);
        else
            bSuccess = bSuccess && rkStorage.Write(auiKey) == BSStorageDefs::NONE;
        bSuccess = bSuccess && akValue && akValue->Save(rkStorage);
        return bSuccess ? BSContainer::Continue : BSContainer::Stop;
    }
private:
    WriteIntMapFunctor<T> &operator=(const WriteIntMapFunctor<T> &);
    bool bSuccess;
    bool bKeyIsFormID;
    BSStorage &rkStorage;
};

class UnregisterAliasForEventsFunctor {
    UnregisterAliasForEventsFunctor(const UnregisterAliasForEventsFunctor &);
public:
    UnregisterAliasForEventsFunctor(BSScript::IObjectHandlePolicy &);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *) const;
private:
    UnregisterAliasForEventsFunctor &operator=(const UnregisterAliasForEventsFunctor &);
    BSScript::IObjectHandlePolicy &rkHandlePolicy;
};

}  // namespace

namespace QuestMgrInternal {

class WaitingOnQuestStartScripts : public BSIntrusiveRefCounted {
    WaitingOnQuestStartScripts(const WaitingOnQuestStartScripts &);
public:
    WaitingOnQuestStartScripts();
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    void ResumeAllScripts(TESQuest *apQuestResumed, bool abStarted, bool abFailed);
    bool Save(BSStorage &arkStorage) const;
    bool Load(const BSStorage &akStorage);
private:
    WaitingOnQuestStartScripts &operator=(const WaitingOnQuestStartScripts &);
    BSTArray<ScriptWithStage> kScripts;
};

class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageScripts(unsigned int auiQuestFormID);
    bool QEmpty() const;
    bool AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    void ClearWait(unsigned int auiStageToWaitFor, unsigned int auiStackID);
    void HandleItemDone(unsigned int auiStageID, unsigned int auiItemID);
    bool Save(BSStorage &arkStorage) const;
    bool Load(const BSStorage &akStorage);
private:
    unsigned int uiQuestFormID;
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts>, BSTDefaultScatterTable> kStages;
};

class WaitingOnProcessEventScripts : public BSIntrusiveRefCounted {
    WaitingOnProcessEventScripts(const WaitingOnProcessEventScripts &);
public:
    WaitingOnProcessEventScripts();
    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    void ResumeAllScripts(bool abQuestStarted);
    bool Save(BSStorage &arkStorage) const;
    bool Load(const BSStorage &akStorage);
private:
    WaitingOnProcessEventScripts &operator=(const WaitingOnProcessEventScripts &);
    BSTArray<ScriptWithStage> kScripts;
};

}  // namespace QuestMgrInternal

}  // namespace GameScript
