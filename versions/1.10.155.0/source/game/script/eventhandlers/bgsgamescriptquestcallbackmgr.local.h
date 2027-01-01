#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bstsmartpointer.h"

class BGSBaseAlias;
class BSStorage;
class BSTArrayHeapAllocator;
class TESQuest;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; struct IObjectHandlePolicy; }
namespace GameScript { struct SuspendedScript; }
namespace GameScript { namespace QuestMgrInternal { class WaitingOnProcessEventScripts; class WaitingOnQuestStartScripts; }}

namespace GameScript {

namespace `anonymous-namespace' {

struct ScriptWithStage {
    ScriptWithStage(const GameScript::`anonymous-namespace'::ScriptWithStage &);
    ScriptWithStage(bool, unsigned int, unsigned int, BSScript::IVirtualMachine *);
    ScriptWithStage();
    GameScript::`anonymous-namespace'::ScriptWithStage & operator=(const GameScript::`anonymous-namespace'::ScriptWithStage &);
    bool Save(BSStorage &) const;
    bool Load(const BSStorage &);
    bool bSetStageOnStart;  // 0x0
    unsigned int uiStageToSet;  // 0x4
    unsigned int uiStackID;  // 0x8
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x10
};

class SaveItemsDoneFunctor {
    SaveItemsDoneFunctor(const GameScript::`anonymous-namespace'::SaveItemsDoneFunctor &);
public:
    SaveItemsDoneFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int, bool);
private:
    GameScript::`anonymous-namespace'::SaveItemsDoneFunctor & operator=(const GameScript::`anonymous-namespace'::SaveItemsDoneFunctor &);
    bool bSuccess;  // 0x0
    BSStorage & rkStorage;  // 0x8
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
    BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator> kScripts;  // 0x8
    BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> kItemsDone;  // 0x20
    unsigned int uiItemsLeft;  // 0x50
};

class WriteScriptsWithStageFunctor {
    WriteScriptsWithStageFunctor(const GameScript::`anonymous-namespace'::WriteScriptsWithStageFunctor &);
public:
    WriteScriptsWithStageFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const GameScript::`anonymous-namespace'::ScriptWithStage &);
private:
    GameScript::`anonymous-namespace'::WriteScriptsWithStageFunctor & operator=(const GameScript::`anonymous-namespace'::WriteScriptsWithStageFunctor &);
    bool bSuccess;  // 0x0
    BSStorage & rkStorage;  // 0x8
};

template <class T>
class WriteIntMapFunctor {
    WriteIntMapFunctor(const GameScript::`anonymous-namespace'::WriteIntMapFunctor<T> &);
public:
    WriteIntMapFunctor(BSStorage &, bool);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int, const T &);
private:
    GameScript::`anonymous-namespace'::WriteIntMapFunctor<T> & operator=(const GameScript::`anonymous-namespace'::WriteIntMapFunctor<T> &);
    bool bSuccess;
    bool bKeyIsFormID;
    BSStorage & rkStorage;
};

class UnregisterAliasForEventsFunctor {
    UnregisterAliasForEventsFunctor(const GameScript::`anonymous-namespace'::UnregisterAliasForEventsFunctor &);
public:
    UnregisterAliasForEventsFunctor(BSScript::IObjectHandlePolicy &);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *) const;
private:
    GameScript::`anonymous-namespace'::UnregisterAliasForEventsFunctor & operator=(const GameScript::`anonymous-namespace'::UnregisterAliasForEventsFunctor &);
    BSScript::IObjectHandlePolicy & rkHandlePolicy;  // 0x0
};

}  // namespace `anonymous-namespace'

namespace QuestMgrInternal {

class WaitingOnQuestStartScripts : public BSIntrusiveRefCounted {
    WaitingOnQuestStartScripts(const GameScript::QuestMgrInternal::WaitingOnQuestStartScripts &);
public:
    WaitingOnQuestStartScripts();
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void ResumeAllScripts(TESQuest * apQuestResumed, bool abStarted, bool abFailed);
    bool Save(BSStorage & arkStorage) const;
    bool Load(const BSStorage & akStorage);
private:
    GameScript::QuestMgrInternal::WaitingOnQuestStartScripts & operator=(const GameScript::QuestMgrInternal::WaitingOnQuestStartScripts &);
    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kScripts;  // 0x8
};

class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    WaitingOnQuestStageScripts(unsigned int auiQuestFormID);
    bool QEmpty() const;
    bool AddWaitingScript(unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void ClearWait(unsigned int auiStageToWaitFor, unsigned int auiStackID);
    void HandleItemDone(unsigned int auiStageID, unsigned int auiItemID);
    bool Save(BSStorage & arkStorage) const;
    bool Load(const BSStorage & akStorage);
private:
    unsigned int uiQuestFormID;  // 0x4
    BSTHashMap<unsigned int, BSTSmartPointer<WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kStages;  // 0x8
};

class WaitingOnProcessEventScripts : public BSIntrusiveRefCounted {
    WaitingOnProcessEventScripts(const GameScript::QuestMgrInternal::WaitingOnProcessEventScripts &);
public:
    WaitingOnProcessEventScripts();
    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void ResumeAllScripts(bool abQuestStarted);
    bool Save(BSStorage & arkStorage) const;
    bool Load(const BSStorage & akStorage);
private:
    GameScript::QuestMgrInternal::WaitingOnProcessEventScripts & operator=(const GameScript::QuestMgrInternal::WaitingOnProcessEventScripts &);
    BSTArray<ScriptWithStage, BSTArrayHeapAllocator> kScripts;  // 0x8
};

}  // namespace QuestMgrInternal

}  // namespace GameScript
